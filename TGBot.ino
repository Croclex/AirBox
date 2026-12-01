// Telegram-бот (Bot API через HTTPS, ArduinoJson 6.x). Работает, когда есть подключение к домашней сети.
// Свой небольшой клиент вместо библиотеки CTBot: она проверяет сервер по зашитому в неё промежуточному
// сертификату, а Telegram сменил цепочку TLS-сертификатов — и соединение не устанавливалось.
// Здесь сервер проверяется встроенным набором корневых сертификатов ESP32 (как при обновлении с GitHub),
// поэтому очередная смена цепочки у Telegram бота не сломает.
//
// Команды: /start, /help, /env (или "Environment") — текущие показания, /version, /update — прошивка.
// Уведомления (новая прошивка и т.п.) уходят в чат, который последним писал боту (запоминается во флеше),
// а если на странице задан разрешённый чат (Tg_AllowedChat) — только ему; остальным бот не отвечает.
// Токен и разрешённый чат — в Settings.ino (меняются на странице: Настройки → Telegram-бот).
//
// Бот работает в сетевой задаче (NetTask.ino), а не в loop(): короткий опрос (getUpdates без ожидания)
// раз в TG_POLL_PERIOD по переиспользуемому TLS-соединению. Ожидание ответа Telegram (при обрыве — до 8 с
// плюс новое рукопожатие) задерживает только эту задачу, веб-страница отвечает сразу.
// Токен, разрешённый чат, очередь уведомлений и время показаний общие с loop() — читаем их под SharedLock.

bool    TG_Bot_Connected = false;
uint8_t TG_Status = 0;          // для страницы: 0 выключен, 1 подключается, 2 на связи, 3 неверный токен, 4 нет связи
int64_t TG_NotifyChat = 0;      // 0 — боту ещё никто не писал
int64_t TG_LastUpdateId = 0;    // последнее обработанное сообщение (offset для getUpdates)
String  TG_Outbox = "";         // уведомления, ждущие отправки
bool    TGBot_Retry = false;    // подключиться сразу, не дожидаясь паузы (после смены токена)
volatile bool TGBot_ResetRequested = false;  // страница сменила токен — сбросить соединение (делает сама задача)
uint8_t TG_Failures = 0;        // ошибок связи подряд: первые повторы — быстрые

// TG_POLL_PERIOD / TG_RETRY_PERIOD — в config.h

static String Fmt(float v, uint8_t decimals) { return isnan(v) ? String("—") : String(v, (unsigned int)decimals); }
static String Fmt(int v) { return v < 0 ? String("—") : String(v); }

String TGBot_BuildEnvironmentText() {
  String updatedAt;
  { SharedLock lock; updatedAt = Data.updatedAt; }
  return "AirBox · " + updatedAt + "\n"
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
  prefs.begin(NVS_NAMESPACE, true);
  TG_NotifyChat = prefs.getLong64("tgChat", 0);
  prefs.end();
}

// Новый токен со страницы (вызывается из loop()): сетевая задача переподключится с ним сама
void TGBot_Reset() {
  bool on;
  { SharedLock lock; on = Tg_Token.length() > 0; }
  TG_Status = on ? 1 : 0;
  TGBot_ResetRequested = true;
}

static String TG_Token() {
  SharedLock lock;
  return Tg_Token;
}

static int64_t TG_AllowedChat() {
  SharedLock lock;
  return Tg_AllowedChat;
}

// Поставить уведомление в очередь: уйдёт, как только бот будет на связи
void TGBot_Notify(const String& text) {
  SharedLock lock;
  if (!Tg_Token.length()) return;  // бот выключен — копить незачем
  if (TG_Outbox.length()) TG_Outbox += "\n\n";
  TG_Outbox += text;
}

// ---------------------------------------------------------------------------
// Bot API: POST https://api.telegram.org/bot<TOKEN>/<method> с JSON-телом.
// Возвращает HTTP-код (200 — успех, 401/404 — неверный токен, <0 — нет соединения), ответ — в body.
// ---------------------------------------------------------------------------
static int TG_Request(const char* method, const String& json, String& body) {
  static NetworkClientSecure client;
  static bool clientReady = false;
  if (!clientReady) {
    client.useBuiltinCACertBundle();  // корневые сертификаты ESP32 — те же, что для GitHub
    clientReady = true;
  }
  HTTPClient http;
  http.setTimeout(8000);
  http.setReuse(true);  // соединение переиспользуется между опросами — TLS-рукопожатие только изредка
  int code = -1;
  if (http.begin(client, String("https://api.telegram.org/bot") + TG_Token() + "/" + method)) {
    http.addHeader("Content-Type", "application/json");
    code = http.POST(json);
    body = code > 0 ? http.getString() : String();
    http.end();
  }
  if (code < 0) {
    // HTTPClient на любую неудачу соединения отвечает -1 — настоящую причину (DNS, TLS…) знает клиент
    char err[96] = "";
    client.lastError(err, sizeof(err));
    Serial.printf("Telegram %s: %s (%s)\n", method, HTTPClient::errorToString(code).c_str(), err[0] ? err : "no TLS error");
    client.stop();  // обрыв — следующее соединение начнётся заново
  }
  return code;
}

static bool TG_SendMessage(int64_t chat, const String& text) {
  DynamicJsonDocument doc(text.length() + 128);  // ArduinoJson экранирует кавычки и переводы строк
  doc["chat_id"] = chat;
  doc["text"] = text;
  String json, body;
  serializeJson(doc, json);
  int code = TG_Request("sendMessage", json, body);
  if (code != 200) Serial.printf("Telegram sendMessage: HTTP %d\n", code);
  return code == 200;
}

// Следующее непрочитанное сообщение. false — сообщений нет или ошибка (тогда переподключение)
static bool TG_GetMessage(int64_t& chat, String& text) {
  String body;
  int code = TG_Request("getUpdates",
                        "{\"offset\":" + String((long long)(TG_LastUpdateId + 1)) +
                          ",\"limit\":1,\"timeout\":0,\"allowed_updates\":[\"message\"]}", body);
  if (code != 200) {
    Serial.printf("Telegram getUpdates: HTTP %d\n", code);
    TG_Bot_Connected = false;
    TG_Status = (code == 401 || code == 404) ? 3 : 4;
    return false;
  }
  StaticJsonDocument<128> filter;
  filter["result"][0]["update_id"] = true;
  filter["result"][0]["message"]["chat"]["id"] = true;
  filter["result"][0]["message"]["text"] = true;
  DynamicJsonDocument doc(2048);
  if (deserializeJson(doc, body, DeserializationOption::Filter(filter))) return false;
  JsonObject u = doc["result"][0];
  if (u.isNull()) return false;
  TG_LastUpdateId = u["update_id"].as<long long>();
  chat = u["message"]["chat"]["id"].as<long long>();
  text = u["message"]["text"] | "";
  return text.length() > 0;  // фото, стикеры и т.п. пропускаем
}

// Пауза до следующей попытки подключения: первые повторы после ошибки связи — быстрые
static unsigned long TG_RetryPeriod() {
  return TG_Failures <= TG_FAST_RETRIES ? TG_START_DELAY : TG_RETRY_PERIOD;
}

// Проверка токена и связи. Заодно пропускает сообщения, пришедшие пока AirBox был выключен,
// чтобы после перезагрузки не выполнить заново старую команду (например, /update).
static bool TG_Connect() {
  String body;
  int code = TG_Request("getMe", "{}", body);
  if (code == 401 || code == 404) {
    Serial.println("Telegram: invalid token, retry in 30 s");
    TG_Status = 3;
    TG_Failures = TG_FAST_RETRIES + 1;  // токен не исправится сам — быстрые повторы ни к чему
    return false;
  }
  if (code != 200) {
    if (TG_Failures < 255) TG_Failures++;
    Serial.printf("Can't reach Telegram (HTTP %d), retry in %lu s\n", code, TG_RetryPeriod() / 1000);
    // статус «нет связи» — только когда не помогли и быстрые повторы, чтобы шестерёнка не мигала жёлтым при включении
    if (TG_Failures > TG_FAST_RETRIES) TG_Status = 4;
    return false;
  }
  TG_Failures = 0;
  if (TG_Request("getUpdates", "{\"offset\":-1,\"limit\":1,\"timeout\":0}", body) == 200) {
    StaticJsonDocument<64> filter;
    filter["result"][0]["update_id"] = true;
    StaticJsonDocument<256> doc;
    if (!deserializeJson(doc, body, DeserializationOption::Filter(filter)) && !doc["result"][0].isNull())
      TG_LastUpdateId = doc["result"][0]["update_id"].as<long long>();
  }
  Serial.println("Telegram bot connected");
  TG_Status = 2;
  return true;
}

// Отправить очередь сейчас (если бот на связи и чат известен)
void TGBot_Flush() {
  TGBot_LoadChat();
  int64_t allowed = TG_AllowedChat();
  int64_t chat = allowed ? allowed : TG_NotifyChat;
  String out;
  { SharedLock lock; out = TG_Outbox; }
  if (!TG_Bot_Connected || chat == 0 || out.length() == 0) return;
  if (!TG_SendMessage(chat, out)) return;
  // пока отправляли, могли добавиться новые уведомления — убираем только отправленное
  SharedLock lock;
  TG_Outbox.remove(0, out.length());
  if (TG_Outbox.startsWith("\n\n")) TG_Outbox.remove(0, 2);
}

void TGBot_Handle() {
  static unsigned long lastAction = 0;
  static unsigned long wifiUpAt = 0;  // когда подключились к домашней сети; 0 — не подключены
  if (TGBot_ResetRequested) {  // новый токен со страницы
    TGBot_ResetRequested = false;
    TG_Bot_Connected = false;
    TG_LastUpdateId = 0;
    TG_Failures = 0;
    TGBot_Retry = true;
  }
  if (!TG_Token().length()) { TG_Status = 0; return; }  // бот выключен
  if (WiFi.status() != WL_CONNECTED) {
    if (TG_Status == 2) TG_Status = 1;
    TG_Bot_Connected = false;
    wifiUpAt = 0;
    return;
  }

  // Сразу после получения IP сеть ещё не готова: в эти секунды запускается синхронизация времени,
  // а точка AirBox переходит на канал роутера. Первое подключение к Telegram — с небольшой паузой.
  if (wifiUpAt == 0) {
    wifiUpAt = millis();
    TG_Failures = 0;
    if (TG_Status != 3) TG_Status = 1;
  }
  if (millis() - wifiUpAt < TG_START_DELAY) return;

  unsigned long period = TG_Bot_Connected ? TG_POLL_PERIOD : TG_RetryPeriod();
  if (!TGBot_Retry && lastAction != 0 && millis() - lastAction < period) return;
  TGBot_Retry = false;
  lastAction = millis();

  if (!TG_Bot_Connected) {
    if (TG_Status != 3 && TG_Status != 4) TG_Status = 1;
    TG_Bot_Connected = TG_Connect();
    return;
  }

  TGBot_ReadMessages();
  TGBot_Flush();
}

String TGBot_VersionText() {
  String latest;
  { SharedLock lock; latest = FW_LatestVersion; }
  String s = "Прошивка AirBox v" FW_VERSION;
  if (latest.length()) s += "\nДоступна v" + latest + " — /update, чтобы установить";
  else s += "\nЭто последняя версия";
  return s;
}

void TGBot_ReadMessages() {
  int64_t chat;
  String text;
  if (!TG_GetMessage(chat, text)) return;

  // задан разрешённый чат — остальным не отвечаем
  int64_t allowed = TG_AllowedChat();
  if (allowed && chat != allowed) {
    Serial.printf("Telegram: ignored message from chat %lld\n", (long long)chat);
    return;
  }

  // запоминаем, кому слать уведомления
  TGBot_LoadChat();
  if (chat != TG_NotifyChat) {
    TG_NotifyChat = chat;
    Preferences prefs;
    prefs.begin(NVS_NAMESPACE, false);
    prefs.putLong64("tgChat", TG_NotifyChat);
    prefs.end();
  }

  text.trim();
  String reply;
  if (text == "/env" || text.equalsIgnoreCase("Environment")) {
    reply = TGBot_BuildEnvironmentText();
  } else if (text == "/start" || text == "/help") {
    reply = "Привет! Я AirBox.\n/env — текущие показания датчиков\n/version — версия прошивки\n/update — установить новую прошивку";
  } else if (text == "/version") {
    FWUpdate_Check(false);  // свежая информация с GitHub; ответ ниже и есть уведомление
    reply = TGBot_VersionText();
  } else if (text == "/update") {
    if (!FWUpdate_Available()) FWUpdate_Check(false);
    if (FWUpdate_Request()) reply = "";  // ответит сама установка: «⏳ Устанавливаю…»
    else if (FWUpdate_Installing()) reply = "Установка уже идёт";
    else reply = "Новой прошивки нет, установлена последняя: v" FW_VERSION;
  } else {
    reply = "Не знаю такой команды. /help — список команд";
  }
  if (reply.length()) TG_SendMessage(chat, reply);
}
