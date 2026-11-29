// Telegram-бот (CTBot 2.1.x, ArduinoJson 6.19.4). Работает, когда есть подключение к домашней сети.
// Команды: /start, /help, /env (или "Environment") — текущие показания, /version, /update — прошивка; остальное — эхо.
// Уведомления (новая прошивка и т.п.) уходят в чат, который последним писал боту (запоминается во флеше).
CTBot TG_Bot;
bool TG_Bot_Connected = false;
int64_t TG_NotifyChat = 0;   // 0 — боту ещё никто не писал
String  TG_Outbox     = "";  // уведомления, ждущие отправки

const unsigned long TG_POLL_PERIOD  = 3000UL;   // опрос новых сообщений
const unsigned long TG_RETRY_PERIOD = 30000UL;  // повтор подключения при ошибке

static String Fmt(float v, uint8_t decimals) { return isnan(v) ? String("—") : String(v, (unsigned int)decimals); }
static String Fmt(int v) { return v < 0 ? String("—") : String(v); }

String TGBot_BuildEnvironmentText() {
  return "AirBox · " + Data.updatedAt + "\n"
         "Температура: " + Fmt(Data.temperature, 1) + " °C\n"
         "Влажность: " + Fmt(Data.humidity, 0) + " %\n"
         "Давление: " + Fmt(Data.pressure, 0) + " мм рт. ст.\n"
         "CO2: " + Fmt(Data.co2) + " ppm\n"
         "PM1.0: " + Fmt(Data.pm1) + " мкг/м³\n"
         "PM2.5: " + Fmt(Data.pm25) + " мкг/м³\n"
         "PM10: " + Fmt(Data.pm10) + " мкг/м³";
}

static void TGBot_LoadChat() {
  static bool loaded = false;
  if (loaded) return;
  loaded = true;
  Preferences prefs;
  prefs.begin("airbox", true);
  TG_NotifyChat = prefs.getLong64("tgChat", 0);
  prefs.end();
}

// Поставить уведомление в очередь: уйдёт, как только бот будет на связи
void TGBot_Notify(const String& text) {
  if (TG_Outbox.length()) TG_Outbox += "\n\n";
  TG_Outbox += text;
}

// Отправить очередь сейчас (если бот на связи и чат известен)
void TGBot_Flush() {
  TGBot_LoadChat();
  if (!TG_Bot_Connected || TG_NotifyChat == 0 || TG_Outbox.length() == 0) return;
  if (TG_Bot.sendMessage(TG_NotifyChat, TG_Outbox)) TG_Outbox = "";
}

void TGBot_Handle() {
  static unsigned long lastAction = 0;
  if (WiFi.status() != WL_CONNECTED) return;

  unsigned long period = TG_Bot_Connected ? TG_POLL_PERIOD : TG_RETRY_PERIOD;
  if (lastAction != 0 && millis() - lastAction < period) return;
  lastAction = millis();

  if (!TG_Bot_Connected) {
    TG_Bot.setTelegramToken(TG_TOKEN);
    TG_Bot_Connected = TG_Bot.testConnection();
    Serial.println(TG_Bot_Connected ? "Telegram bot connected" : "Can't reach Telegram, retry in 30 s");
    return;
  }

  TGBot_ReadMessages();
  TGBot_Flush();
}

String TGBot_VersionText() {
  String s = "Прошивка AirBox v" FW_VERSION;
  if (FW_LatestVersion.length()) s += "\nДоступна v" + FW_LatestVersion + " — /update, чтобы установить";
  else s += "\nЭто последняя версия";
  return s;
}

void TGBot_ReadMessages() {
  TBMessage msg;
  if (TG_Bot.getNewMessage(msg) != CTBotMessageText) return;

  // запоминаем, кому слать уведомления
  TGBot_LoadChat();
  if (msg.sender.id != TG_NotifyChat) {
    TG_NotifyChat = msg.sender.id;
    Preferences prefs;
    prefs.begin("airbox", false);
    prefs.putLong64("tgChat", TG_NotifyChat);
    prefs.end();
  }

  String text = msg.text;
  text.trim();
  String reply;
  if (text == "/env" || text.equalsIgnoreCase("Environment")) {
    reply = TGBot_BuildEnvironmentText();
  } else if (text == "/start" || text == "/help") {
    reply = "Привет! Я AirBox.\n/env — текущие показания датчиков\n/version — версия прошивки\n/update — установить новую прошивку";
  } else if (text == "/version") {
    FWUpdate_Check();  // свежая информация с GitHub
    reply = TGBot_VersionText();
  } else if (text == "/update") {
    if (FW_LatestVersion.length() == 0) FWUpdate_Check();
    if (FWUpdate_Request()) reply = "";  // ответит сама установка: «⏳ Устанавливаю…»
    else if (FW_State == "installing") reply = "Установка уже идёт";
    else reply = "Новой прошивки нет, установлена последняя: v" FW_VERSION;
  } else {
    reply = "Echo: " + text;
  }
  if (reply.length()) TG_Bot.sendMessage(msg.sender.id, reply);
}
