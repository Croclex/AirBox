// Настройки, которые меняются на странице (окно «Настройки», шестерёнка в шапке) и хранятся во флеше
// (Preferences NVS_NAMESPACE): часовой пояс, пароль точки доступа, токен Telegram-бота и разрешённый чат.
// Пока их не меняли, действуют значения из secrets.h / config.h. Домашняя сеть — в WiFi_OTA_WebServer.ino.

String  Tz_Posix;              // POSIX TZ, например "<+04>-4" или "CET-1CEST,M3.5.0,M10.5.0/3"
String  Ap_Pass;               // пароль точки доступа AirBox
String  Tg_Token;              // токен бота; пусто — бот выключен
int64_t Tg_AllowedChat = 0;    // 0 — бот отвечает всем; иначе только этому чату (и уведомления — ему)
unsigned long Ap_ApplyAt = 0;  // != 0 — когда перезапустить точку с новым паролем (после ответа странице)

// Вызывать первым в setup(): остальные модули берут значения отсюда
void Settings_Load() {
  Preferences prefs;
  prefs.begin(NVS_NAMESPACE, false);
  Tz_Posix       = prefs.isKey("tz")      ? prefs.getString("tz")      : String(TIMEZONE);
  Ap_Pass        = prefs.isKey("apPass")  ? prefs.getString("apPass")  : String(AP_PASSWORD);
  Tg_Token       = prefs.isKey("tgToken") ? prefs.getString("tgToken") : String(TG_TOKEN);
  Tg_AllowedChat = prefs.getLong64("tgAllow", 0);
  prefs.end();
}

// Часовой пояс: сразу меняет местное время. В DS3231 хранится местное время — пересчитываем его в новый пояс.
bool Settings_SetTimezone(const String& tz) {
  if (tz.length() == 0 || tz.length() > 48) return false;
  Preferences prefs;
  prefs.begin(NVS_NAMESPACE, false);
  prefs.putString("tz", tz);
  prefs.end();
  Time_ChangeTimezone(tz);
  Serial.println("Timezone: " + tz);
  return true;
}

// Пароль точки доступа: 8–63 символа. Точка перезапускается через полсекунды, чтобы ответ странице успел уйти;
// подключённые к «AirBox» устройства при этом отключатся.
bool Settings_SetApPassword(const String& pass) {
  if (pass.length() < 8 || pass.length() > 63) return false;
  Preferences prefs;
  prefs.begin(NVS_NAMESPACE, false);
  prefs.putString("apPass", pass);
  prefs.end();
  Ap_Pass = pass;
  Ap_ApplyAt = millis() + 500;
  if (!Ap_ApplyAt) Ap_ApplyAt = 1;
  Serial.println("AP password changed");
  return true;
}

// Токен (пустой — выключить бота) и разрешённый чат. Бот переподключится с новым токеном сам.
bool Settings_SetTelegram(const String& token, int64_t allowedChat) {
  Preferences prefs;
  prefs.begin(NVS_NAMESPACE, false);
  prefs.putString("tgToken", token);
  prefs.putLong64("tgAllow", allowedChat);
  prefs.end();
  {
    SharedLock lock;
    Tg_Token = token;
    Tg_AllowedChat = allowedChat;
  }
  TGBot_Reset();
  Serial.println(token.length() ? "Telegram settings changed" : "Telegram bot disabled");
  return true;
}

// Вызывать в loop(): отложенный перезапуск точки доступа
void Settings_Handle() {
  if (Ap_ApplyAt && (long)(millis() - Ap_ApplyAt) >= 0) {
    Ap_ApplyAt = 0;
    WiFi.softAP(AP_SSID, Ap_Pass.c_str());
    Serial.println("AP restarted with new password");
  }
}
