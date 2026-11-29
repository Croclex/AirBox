// AirBox — метеостанция на ESP32-C6
// Датчики: PMS9103M (UART0, GPIO20/21), MH-Z19B (UART1, GPIO19/20), BME280 (I2C), часы DS3231 (I2C)
//
// Настройки платы в Arduino IDE:
//   Board:            ESP32C6 Dev Module
//   USB CDC On Boot:  Enabled   (Serial-монитор через USB, UART0 свободен для датчика)
//   Partition Scheme: Minimal SPIFFS (1.9MB APP with OTA)
//
// Библиотеки: Adafruit BME280, Adafruit Unified Sensor, MH-Z19 (WifWaf),
//             CTBot 2.1.x + ArduinoJson 6.19.4. WebServer/ArduinoOTA/ESPmDNS входят в ядро ESP32.

#include <Arduino.h>
#include <Wire.h>
#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>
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
#include "CTBot.h"
#include "secrets.h"
#include "index_html.h"

#if !ARDUINO_USB_CDC_ON_BOOT
#error "Включите Tools -> USB CDC On Boot: Enabled (UART0 используется датчиком PMS9103M)"
#endif

// Версия прошивки. Перед публикацией релиза на GitHub увеличьте её и поставьте тот же тег (v1.0.1) — см. FW_Update.ino
#define FW_VERSION "1.0.0"

// I2C: BME280 (0x76/0x77) и DS3231 (0x68) на одной шине
#define I2C_SDA 4
#define I2C_SCL 5

// Периоды
const unsigned long SENSORS_UPDATE_PERIOD = 15000UL;     // 15 сек — опрос датчиков (= период обновления страницы)
const unsigned long NTP_SYNC_PERIOD       = 86400000UL;  // 24 часа

bool PerformanceMode = true;

// Последние показания — общий источник для веб-страницы и Telegram-бота
struct SensorData {
  float temperature = NAN;  // °C
  float humidity    = NAN;  // %
  float pressure    = NAN;  // мм рт. ст.
  int   co2         = -1;   // ppm, -1 = нет данных
  int   pm1         = -1;   // мкг/м³
  int   pm25        = -1;
  int   pm10        = -1;
  String updatedAt  = "--"; // время последнего обновления с DS3231, напр. "14:30 8 Nov 2026"
};
SensorData Data;

// История для графиков на веб-странице: последние HISTORY_SIZE измерений (кольцевой буфер)
const uint8_t HISTORY_SIZE = 40;  // 40 × 15 сек = 10 минут
struct HistoryPoint {
  float temperature, humidity, pressure;
  int16_t co2, pm1, pm25, pm10;  // -1 = нет данных
  char time[6];                  // "ЧЧ:ММ"
};
HistoryPoint History[HISTORY_SIZE];
uint8_t HistoryCount = 0;  // сколько точек заполнено
uint8_t HistoryHead  = 0;  // куда писать следующую

unsigned long SensorsLastUpdate = 0;

// Состояние микроконтроллера для веб-страницы (обновляется вместе с датчиками)
struct SystemInfo {
  float    cpuLoad     = NAN;  // %, загрузка процессора за последние 15 сек
  uint32_t cpuMHz      = 0;
  uint32_t heapTotal   = 0;    // байт, оперативная память (куча)
  uint32_t heapUsed    = 0;
  uint32_t sketchUsed  = 0;    // байт, размер прошивки во флеше
  uint32_t sketchTotal = 0;    // байт, размер раздела под прошивку
};
SystemInfo Sys;

///////////////////////////////////////////////////////
void setup() {
  Serial.begin(115200);
  Wire.begin(I2C_SDA, I2C_SCL);
  delay(500);

#ifdef RGB_BUILTIN
  rgbLedWrite(RGB_BUILTIN, 32, 32, 32);  // индикация запуска
  delay(100);
  rgbLedWrite(RGB_BUILTIN, 0, 0, 0);
#endif

  RTC_Start();
  BME280_Start();
  MHZ19B_Start();
  PMS9103M_Start();

  WiFi_Start();
  WebServer_Start();
  OTA_Start();
  FWUpdate_Start();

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

  TGBot_Handle();
  FWUpdate_Handle();  // проверка новой прошивки на GitHub и установка по запросу
}

void UpdateSensors() {
  SensorsLastUpdate = millis();
  BME280_UpdateData();
  MHZ19B_UpdateCO2();
  PMS9103M_UpdateData();
  Data.updatedAt = RTC_FormatNow();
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
