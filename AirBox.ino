// AirBox — метеостанция на ESP32-C6
// Датчики: PMS9103M (UART0), MH-Z19B (UART1), BME280 (I2C), часы DS3231 (I2C). Пины и настройки — в config.h
//
// Настройки платы в Arduino IDE:
//   Board:            ESP32C6 Dev Module
//   USB CDC On Boot:  Enabled   (Serial-монитор через USB, UART0 свободен для датчика)
//   Partition Scheme: Minimal SPIFFS (1.9MB APP with OTA)
//
// Библиотеки: Adafruit BME280, Adafruit Unified Sensor, MH-Z19 (WifWaf),
//             ArduinoJson 6.x. WebServer/ArduinoOTA/ESPmDNS входят в ядро ESP32 (Telegram — свой клиент в TGBot.ino).

#include <Arduino.h>
#include <Wire.h>
#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <DNSServer.h>
#include <ArduinoOTA.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME280.h>
#include <MHZ19.h>
#include <time.h>
#include <esp_timer.h>
#include <HTTPClient.h>
#include <HTTPUpdate.h>
#include <NetworkClientSecure.h>
#include <Preferences.h>
#include <ArduinoJson.h>  // 6.x: ответы GitHub и Telegram
#include "config.h"   // пины, периоды, версия прошивки и т. п.
#include "secrets.h"
#include "index_html_gz.h"  // страница (сжатая); исходник — index_html.h, сжимает preview/make_preview.py

#if !ARDUINO_USB_CDC_ON_BOOT
#error "Включите Tools -> USB CDC On Boot: Enabled (UART0 используется датчиком PMS9103M)"
#endif

bool PerformanceMode = true;

SensorData Data;  // последние показания (типы — в config.h)

// История для графиков на веб-странице: последние HISTORY_SIZE измерений (кольцевой буфер)
HistoryPoint History[HISTORY_SIZE];
uint8_t HistoryCount = 0;  // сколько точек заполнено
uint8_t HistoryHead  = 0;  // куда писать следующую

unsigned long SensorsLastUpdate = 0;

SystemInfo Sys;   // состояние микроконтроллера

SemaphoreHandle_t Shared_Mutex = nullptr;  // замок для данных, общих с сетевой задачей (см. config.h)

///////////////////////////////////////////////////////
void setup() {
  Shared_Mutex = xSemaphoreCreateRecursiveMutex();  // до всего остального: замок нужен уже в Settings_Load / FWUpdate_Start
  Serial.begin(115200);
  Settings_Load();  // часовой пояс, пароль точки, Telegram — из памяти (или secrets.h)
  Wire.begin(I2C_SDA, I2C_SCL);
  delay(500);

#ifdef RGB_BUILTIN
  rgbLedWrite(RGB_BUILTIN, 32, 32, 32);  // индикация запуска
  delay(100);
  rgbLedWrite(RGB_BUILTIN, 0, 0, 0);
#endif

  RTC_Start();
  Time_ApplyTimezone();
  BME280_Start();
  MHZ19B_Start();
  PMS9103M_Start();

  WiFi_Start();
  WebServer_Start();
  OTA_Start();
  FWUpdate_Start();
  NetTask_Start();  // Telegram-бот и проверка прошивки — в своей задаче, не задерживают веб-страницу

  // Размер прошивки и раздела не меняется во время работы — считаем один раз
  Sys.cpuMHz      = ESP.getCpuFreqMHz();
  Sys.sketchUsed  = ESP.getSketchSize();
  Sys.sketchTotal = ESP.getFreeSketchSpace();  // размер OTA-раздела = максимум для прошивки

  UpdateSensors();
}

///////////////////////////////////////////////////////
void loop() {
  if (PerformanceMode) {
    PerformanceModeLoop();
  } else {
    EconomyModeLoop();
  }
  // Пауза 1 мс отдаёт процессор задаче простоя: без неё loop() крутится непрерывно,
  // загрузка всегда была бы 100%, а чип — зря грелся
  delay(1);
}

void PerformanceModeLoop() {
  ArduinoOTA.handle();
  WebServer_Handle();
  WiFi_Handle();
  PMS9103M_Poll();  // неблокирующий разбор кадров PMS9103M

  if (millis() - SensorsLastUpdate >= SENSORS_UPDATE_PERIOD) {
    UpdateSensors();
  }

  Settings_Handle();  // отложенный перезапуск точки доступа после смены пароля
  // TGBot_Handle() и FWUpdate_Handle() работают в сетевой задаче (NetTask.ino)
}

void UpdateSensors() {
  SensorsLastUpdate = millis();
  BME280_UpdateData();
  MHZ19B_UpdateCO2();
  PMS9103M_UpdateData();
  String now = RTC_FormatNow();
  { SharedLock lock; Data.updatedAt = now; }
  History_Add();
  System_Update();
}

// Загрузка CPU = 100% − доля времени задачи простоя (IDLE) с прошлого вызова.
// Счётчики FreeRTOS в микросекундах (esp_timer), 32 бита — разность корректна и при переполнении.
void System_Update() {
  static uint32_t lastIdle = 0, lastTotal = 0;
  uint32_t idle  = ulTaskGetIdleRunTimeCounter();
  uint32_t total = (uint32_t)esp_timer_get_time();
  if (lastTotal != 0 && total != lastTotal) {
    float idlePct = 100.0f * (float)(idle - lastIdle) / (float)(total - lastTotal);
    Sys.cpuLoad = constrain(100.0f - idlePct, 0.0f, 100.0f);
  }
  lastIdle  = idle;
  lastTotal = total;

  Sys.heapTotal = ESP.getHeapSize();
  Sys.heapUsed  = Sys.heapTotal - ESP.getFreeHeap();
}

void History_Add() {
  HistoryPoint& p = History[HistoryHead];
  p.temperature = Data.temperature;
  p.humidity    = Data.humidity;
  p.pressure    = Data.pressure;
  p.co2  = Data.co2;
  p.pm1  = Data.pm1;
  p.pm25 = Data.pm25;
  p.pm10 = Data.pm10;
  strlcpy(p.time, Data.updatedAt.substring(0, 5).c_str(), sizeof(p.time));  // "14:30 9 Nov 2026" -> "14:30"

  HistoryHead = (HistoryHead + 1) % HISTORY_SIZE;
  if (HistoryCount < HISTORY_SIZE) HistoryCount++;
}

// i = 0 — самая старая точка, HistoryCount-1 — самая новая
const HistoryPoint& History_Get(uint8_t i) {
  return History[(HistoryHead + HISTORY_SIZE - HistoryCount + i) % HISTORY_SIZE];
}

void EconomyModeLoop() {
  //Turn off all connectivity interfaces such as WiFi, Bluetooth
  //WiFi_Sleep();
  //Bluetooth_Sleep();
  //Turn on sleep mode for all sensors
  BME280_SleepMode();
  MHZ19B_Sleep();
  PMS9103M_Sleep();
}

void writeRegister(uint8_t device_Address, uint8_t reg, uint8_t value) {
  Wire.beginTransmission(device_Address);
  Wire.write(reg);
  Wire.write(value);
  Wire.endTransmission();
}

uint8_t readRegister(uint8_t device_Address, uint8_t reg) {
  Wire.beginTransmission(device_Address);
  Wire.write(reg);
  Wire.endTransmission();
  Wire.requestFrom(device_Address, (uint8_t)1);
  return Wire.read();
}
