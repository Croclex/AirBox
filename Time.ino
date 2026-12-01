// Часы реального времени DS3231 (I2C 0x68) + синхронизация с NTP через домашнюю сеть.
// В DS3231 хранится местное время (часовой пояс — Tz_Posix из Settings.ino, по умолчанию GMT+4).
#include <esp_sntp.h>

// DS3231_ADDRESS, NTP_SERVER, TIMEZONE (пояс по умолчанию) — в config.h
const char* MONTH_NAMES[12] = { "Jan", "Feb", "Mar", "Apr", "May", "Jun",
                                "Jul", "Aug", "Sep", "Oct", "Nov", "Dec" };

bool RTC_Ok = false;
bool NTP_Started = false;
volatile bool NTP_TimeReceived = false;  // выставляется из задачи SNTP

static uint8_t bcd2dec(uint8_t v) { return (v >> 4) * 10 + (v & 0x0F); }
static uint8_t dec2bcd(uint8_t v) { return ((v / 10) << 4) | (v % 10); }

void RTC_Start() {
  Wire.beginTransmission(DS3231_ADDRESS);
  RTC_Ok = (Wire.endTransmission() == 0);
  Serial.println(RTC_Ok ? "DS3231 connected" : "DS3231 NOT found");
  if (RTC_Ok && (readRegister(DS3231_ADDRESS, 0x0F) & 0x80)) {
    Serial.println("DS3231 lost power — time is invalid until NTP sync");
  }
}

// false — DS3231 недоступен или время в нём недостоверно (флаг OSF: часы останавливались)
bool RTC_Read(struct tm& t) {
  if (!RTC_Ok) return false;
  if (readRegister(DS3231_ADDRESS, 0x0F) & 0x80) return false;
  Wire.beginTransmission(DS3231_ADDRESS);
  Wire.write(0x00);
  if (Wire.endTransmission() != 0) return false;
  if (Wire.requestFrom((uint8_t)DS3231_ADDRESS, (uint8_t)7) != 7) return false;

  uint8_t r[7];
  for (uint8_t i = 0; i < 7; i++) r[i] = Wire.read();
  t.tm_sec  = bcd2dec(r[0] & 0x7F);
  t.tm_min  = bcd2dec(r[1] & 0x7F);
  t.tm_hour = bcd2dec(r[2] & 0x3F);  // 24-часовой режим
  t.tm_wday = (r[3] & 0x07) - 1;     // DS3231: 1..7, tm: 0..6
  t.tm_mday = bcd2dec(r[4] & 0x3F);
  t.tm_mon  = bcd2dec(r[5] & 0x1F) - 1;
  t.tm_year = bcd2dec(r[6]) + 100;   // 2000..2099
  return true;
}

void RTC_Write(const struct tm& t) {
  if (!RTC_Ok) return;
  Wire.beginTransmission(DS3231_ADDRESS);
  Wire.write(0x00);
  Wire.write(dec2bcd(t.tm_sec));
  Wire.write(dec2bcd(t.tm_min));
  Wire.write(dec2bcd(t.tm_hour));
  Wire.write(dec2bcd(t.tm_wday + 1));
  Wire.write(dec2bcd(t.tm_mday));
  Wire.write(dec2bcd(t.tm_mon + 1));
  Wire.write(dec2bcd(t.tm_year - 100));
  Wire.endTransmission();
  writeRegister(DS3231_ADDRESS, 0x0F, readRegister(DS3231_ADDRESS, 0x0F) & ~0x80);  // сброс флага OSF
}

static void NTP_SyncCallback(struct timeval* tv) {
  NTP_TimeReceived = true;
}

// Вызывать после подключения к домашней сети. SNTP сам повторяет синхронизацию (раз в час по умолчанию).
void NTP_Start() {
  if (NTP_Started) return;
  sntp_set_time_sync_notification_cb(NTP_SyncCallback);
  configTzTime(Tz_Posix.c_str(), NTP_SERVER);
  NTP_Started = true;
}

// Местное время в системе (getLocalTime) — по поясу Tz_Posix
void Time_ApplyTimezone() {
  setenv("TZ", Tz_Posix.c_str(), 1);
  tzset();
}

// Смена пояса со страницы: время в DS3231 (местное по старому поясу) пересчитывается в новый пояс
void Time_ChangeTimezone(const String& tz) {
  struct tm t = {};
  bool rtc = RTC_Read(t);
  time_t utc = 0;
  if (rtc) {
    t.tm_isdst = -1;
    utc = mktime(&t);  // старый пояс ещё действует
  }
  Tz_Posix = tz;
  Time_ApplyTimezone();
  if (rtc && utc > 0) {
    struct tm local;
    localtime_r(&utc, &local);
    RTC_Write(local);
  }
  String now = RTC_FormatNow();
  SharedLock lock;
  Data.updatedAt = now;
}

// Вызывать в loop(): при получении времени из интернета записывает его в DS3231
void RTC_Handle() {
  static unsigned long lastWrite = 0;
  if (!NTP_TimeReceived) return;
  NTP_TimeReceived = false;
  if (lastWrite != 0 && millis() - lastWrite < NTP_SYNC_PERIOD) return;  // в RTC пишем не чаще раза в сутки

  struct tm now;
  if (getLocalTime(&now, 0)) {
    RTC_Write(now);
    lastWrite = millis();
    Serial.println("DS3231 synced from NTP: " + RTC_FormatNow());
  }
}

// Текущее время в формате "14:30 8 Nov 2026". Если DS3231 недоступен — системные часы (после NTP).
String RTC_FormatNow() {
  struct tm t;
  if (!RTC_Read(t) && !getLocalTime(&t, 0)) return "--";
  if (t.tm_mon < 0 || t.tm_mon > 11) return "--";
  char buf[24];
  snprintf(buf, sizeof(buf), "%02d:%02d %d %s %d",
           t.tm_hour, t.tm_min, t.tm_mday, MONTH_NAMES[t.tm_mon], t.tm_year + 1900);
  return String(buf);
}

// Только "ЧЧ:ММ" — для дисплея SSD1306
String WhatTime() {
  return RTC_FormatNow().substring(0, 5);
}
