// WiFi (точка доступа AirBox + подключение к домашней сети), OTA-обновление и веб-страница
WebServer server(80);
bool STA_WasConnected = false;

// Домашняя сеть: имя и пароль хранятся в энергонезависимой памяти (Preferences NVS_NAMESPACE: staSsid / staPass).
// Пока их не вводили на странице — берутся STA_SSID / STA_PASSWORD из secrets.h.
String STA_Ssid, STA_Pass;
unsigned long STA_ApplyAt = 0;  // != 0 — через сколько переподключиться к новой сети (после ответа странице)
bool STA_ScanPaused = false;      // попытки подключения остановлены на время поиска сетей
unsigned long STA_ScanAt = 0;     // когда начали поиск

void WiFi_LoadCreds() {
  Preferences prefs;
  prefs.begin(NVS_NAMESPACE, false);
  STA_Ssid = prefs.isKey("staSsid") ? prefs.getString("staSsid") : String(STA_SSID);
  STA_Pass = prefs.isKey("staPass") ? prefs.getString("staPass") : String(STA_PASSWORD);
  prefs.end();
}

void WiFi_Connect() {
  STA_WasConnected = false;
  STA_ScanPaused = false;
  WiFi.setAutoReconnect(true);
  WiFi.disconnect(false, false);
  if (STA_Ssid.length()) {
    Serial.printf("Connecting to \"%s\"...\n", STA_Ssid.c_str());
    WiFi.begin(STA_Ssid.c_str(), STA_Pass.c_str());
  }
}

// Новые данные со страницы: сохраняем сразу, переподключаемся чуть позже — чтобы ответ успел уйти
// (если страница открыта через домашнюю сеть, после переподключения связь с ней пропадёт)
void WiFi_SetCreds(const String& ssid, const String& pass) {
  Preferences prefs;
  prefs.begin(NVS_NAMESPACE, false);
  prefs.putString("staSsid", ssid);
  prefs.putString("staPass", pass);
  prefs.end();
  STA_Ssid = ssid;
  STA_Pass = pass;
  STA_ApplyAt = millis() + 500;
  if (!STA_ApplyAt) STA_ApplyAt = 1;
}

// Состояние подключения для страницы: ok | connecting | nossid (сеть не найдена) | fail (неверный пароль) | none
const char* WiFi_StaState() {
  if (!STA_Ssid.length()) return "none";
  switch (WiFi.status()) {
    case WL_CONNECTED:      return "ok";
    case WL_NO_SSID_AVAIL:  return "nossid";
    case WL_CONNECT_FAILED: return "fail";
    default:                return "connecting";
  }
}

// DNS-сервер в сети «AirBox»: на любое имя (airbox.local, airbox, что угодно) отвечает адресом платы 192.168.4.1.
// Нужен, потому что многие телефоны в сети без интернета не находят адреса .local через mDNS.
// Заодно телефон считает сеть «требующей входа» и сам открывает панель после подключения.
DNSServer AP_Dns;

// Поиск сетей (окно «Домашняя сеть»). Пока плата пытается подключиться к недоступной домашней сети, ядро ESP32
// повторяет попытки без перерыва, а во время попытки Wi-Fi отказывается искать сети (или обрывает поиск).
// Поэтому на время поиска попытки останавливаем (disconnect — ядро само не переподключается) и возобновляем после.

int16_t WiFi_StartScan() {
  if (WiFi.status() != WL_CONNECTED && STA_Ssid.length()) {
    WiFi.setAutoReconnect(false);  // иначе ядро может тут же начать новую попытку
    WiFi.disconnect(false, false);
    STA_ScanPaused = true;
    delay(50);  // дать прерваться текущей попытке подключения
  }
  STA_ScanAt = millis();
  WiFi.scanDelete();
  int16_t r = WiFi.scanNetworks(true);
  if (r == WIFI_SCAN_FAILED) {  // попытка подключения ещё не успела прерваться — ещё раз
    delay(200);
    r = WiFi.scanNetworks(true);
  }
  Serial.println(r == WIFI_SCAN_FAILED ? "WiFi scan: failed to start" : "WiFi scan: started");
  return r;
}

void WiFi_Start() {
  WiFi.setHostname(HOSTNAME);  // имя AirBox в списке устройств роутера (задаётся до включения WiFi)
  WiFi.mode(WIFI_AP_STA);
  // Энергосбережение радио выключено. По умолчанию ядро включает его (WIFI_PS_MIN_MODEM):
  // радио дремлет между маяками роутера, и ответы точки AirBox приходят с задержками
  // в сотни миллисекунд — страница грузится долго, соединения рвутся. Плата питается от сети, экономить незачем.
  WiFi.setSleep(false);
  // IPv6 (локальный адрес fe80::…) — ради быстрого http://AirBox.local. Браузер спрашивает у mDNS сразу
  // IPv4- и IPv6-адрес и ждёт оба ответа; без IPv6 плата на второй вопрос молчит, и поиск висит 5 секунд.
  WiFi.enableIPv6();
  WiFi.softAPenableIPv6();
  WiFi.softAP(AP_SSID, Ap_Pass.c_str());  // пароль — из памяти (Настройки → Точка доступа) или secrets.h
  Serial.print("AP \"" AP_SSID "\" started, IP: ");
  Serial.println(WiFi.softAPIP());
  Serial.printf("WiFi power save: %s\n", WiFi.getSleep() == WIFI_PS_NONE ? "off" : "ON");
  AP_Dns.setErrorReplyCode(DNSReplyCode::NoError);
  AP_Dns.start(53, "*", WiFi.softAPIP());

  // Подключение к домашней сети не блокирует запуск: AirBox и страница работают и без неё
  WiFi.setAutoReconnect(true);
  WiFi_LoadCreds();
  WiFi_Connect();
}

void WiFi_Handle() {
  AP_Dns.processNextRequest();
  // поиск закончился (или завис дольше 25 с) — снова подключаемся к домашней сети.
  // Не раньше чем через 3 с: страница может сразу запустить повторный поиск.
  unsigned long sinceScan = millis() - STA_ScanAt;
  if (STA_ScanPaused && ((sinceScan > 3000 && WiFi.scanComplete() != WIFI_SCAN_RUNNING) || sinceScan > 25000)) {
    STA_ScanPaused = false;
    WiFi.setAutoReconnect(true);
    WiFi_Connect();
  }
  if (STA_ApplyAt && (long)(millis() - STA_ApplyAt) >= 0) {
    STA_ApplyAt = 0;
    WiFi_Connect();
  }
  bool connected = WiFi.status() == WL_CONNECTED;
  if (connected && !STA_WasConnected) {
    Serial.printf("Connected to \"%s\", IP: ", STA_Ssid.c_str());
    Serial.println(WiFi.localIP());
    NTP_Start();
  } else if (!connected && STA_WasConnected) {
    Serial.println("Home WiFi lost, reconnecting...");
  }
  STA_WasConnected = connected;
  RTC_Handle();
}

// Примечание: при подключении к домашней сети точка AirBox переходит на её WiFi-канал
// (у ESP32-C6 один радиомодуль) — клиенты AirBox на мгновение переподключатся.

void WiFi_Sleep() {}
void WiFi_Wake() {}

///////////////////////// OTA /////////////////////////
// Порт HOSTNAME ("AirBox") появится в Arduino IDE (Tools -> Port -> Network). Работает и в сети AirBox (192.168.4.1),
// и в домашней сети.
void OTA_Start() {
  ArduinoOTA.setHostname(HOSTNAME);
  ArduinoOTA.setPassword(OTA_PASSWORD);

  ArduinoOTA
    .onStart([]() {
      Serial.println(ArduinoOTA.getCommand() == U_FLASH ? "OTA: start (sketch)" : "OTA: start (filesystem)");
    })
    .onEnd([]() {
      Serial.println("\nOTA: done");
    })
    .onProgress([](unsigned int progress, unsigned int total) {
      static unsigned int lastPct = 101;
      unsigned int pct = progress * 100UL / total;
      if (pct != lastPct && pct % 10 == 0) Serial.printf("OTA: %u%%\n", pct);
      lastPct = pct;
    })
    .onError([](ota_error_t error) {
      const char* msg = error == OTA_AUTH_ERROR    ? "Auth Failed"
                      : error == OTA_BEGIN_ERROR   ? "Begin Failed"
                      : error == OTA_CONNECT_ERROR ? "Connect Failed"
                      : error == OTA_RECEIVE_ERROR ? "Receive Failed"
                      : error == OTA_END_ERROR     ? "End Failed"
                                                   : "Unknown";
      Serial.printf("OTA error[%u]: %s\n", error, msg);
    });

  ArduinoOTA.begin();  // также запускает mDNS: http://AirBox.local
  MDNS.addService("http", "tcp", 80);
}

///////////////////////// Веб-сервер /////////////////////////
// HTML страницы — в index_html.h; в прошивку попадает его сжатая копия index_html_gz.h (preview/make_preview.py)

// Версия страницы = контрольная сумма её HTML (FNV-1a, считает make_preview.py). Меняется только при изменении страницы.
// Страница запоминает версию из первого ответа /data; если после OTA пришла другая — предлагает обновиться.
const uint32_t PageVersion = INDEX_HTML_VERSION;

static String JsonNum(float v, uint8_t decimals) {
  return isnan(v) ? String("null") : String(v, (unsigned int)decimals);
}

static String JsonInt(int v) {
  return v < 0 ? String("null") : String(v);
}

// Строка в кавычках для JSON (имя сети может содержать " и \)
static String JsonStr(const String& v) {
  String out = "\"";
  for (size_t i = 0; i < v.length(); i++) {
    char c = v[i];
    if (c == '"' || c == '\\') out += '\\';
    if ((uint8_t)c < 0x20) continue;
    out += c;
  }
  return out + "\"";
}

void WebServer_HandleData() {
  String json;
  json.reserve(520);
  SharedLock lock;  // время показаний и сведения о прошивке пишет и сетевая задача; строим ответ без сетевых запросов
  json  = "{\"time\":\"" + Data.updatedAt + "\"";
  json += ",\"temperature\":" + JsonNum(Data.temperature, 1);
  json += ",\"humidity\":" + JsonNum(Data.humidity, 1);
  json += ",\"pressure\":" + JsonNum(Data.pressure, 1);
  json += ",\"co2\":" + JsonInt(Data.co2);
  json += ",\"pm1\":" + JsonInt(Data.pm1);
  json += ",\"pm25\":" + JsonInt(Data.pm25);
  json += ",\"pm10\":" + JsonInt(Data.pm10);
  // состояние микроконтроллера
  json += ",\"cpu\":" + JsonNum(Sys.cpuLoad, 1);
  json += ",\"cpuMHz\":" + String(Sys.cpuMHz);
  json += ",\"heapUsed\":" + String(Sys.heapUsed);
  json += ",\"heapTotal\":" + String(Sys.heapTotal);
  json += ",\"flashUsed\":" + String(Sys.sketchUsed);
  json += ",\"flashTotal\":" + String(Sys.sketchTotal);
  json += ",\"ver\":\"" + String(PageVersion, HEX) + "\"";
  // прошивка: текущая, найденная на GitHub (null — нет новее), состояние установки
  json += ",\"fw\":\"" FW_VERSION "\"";
  json += ",\"fwNew\":" + (FW_LatestVersion.length() ? "\"" + FW_LatestVersion + "\"" : String("null"));
  json += ",\"fwState\":\"" + FW_State + "\"";
  // домашняя сеть: имя, состояние, IP в ней (пароль странице не отдаётся)
  json += ",\"sta\":" + JsonStr(STA_Ssid);
  json += ",\"staSt\":\"" + String(WiFi_StaState()) + "\"";
  json += ",\"tgSt\":" + String(TG_Status);  // для значка шестерёнки: бот не отвечает — жёлтая
  json += ",\"staIp\":\"" + (WiFi.status() == WL_CONNECTED ? WiFi.localIP().toString() : String("")) + "\"";
  json += "}";
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json", json);
}

// История для графиков: {"time":["14:30",...],"co2":[812,null,...],...}, от старых к новым
void WebServer_HandleHistory() {
  String json;
  json.reserve(3500);  // ~85 байт на точку × HISTORY_SIZE
  json = "{\"time\":[";
  for (uint8_t i = 0; i < HistoryCount; i++) {
    if (i) json += ',';
    json += '"';
    json += History_Get(i).time;
    json += '"';
  }

  // одна строка-массив на каждый показатель
  auto addFloat = [&](const char* name, float HistoryPoint::*field, uint8_t decimals) {
    json += "],\"";
    json += name;
    json += "\":[";
    for (uint8_t i = 0; i < HistoryCount; i++) {
      if (i) json += ',';
      json += JsonNum(History_Get(i).*field, decimals);
    }
  };
  auto addInt = [&](const char* name, int16_t HistoryPoint::*field) {
    json += "],\"";
    json += name;
    json += "\":[";
    for (uint8_t i = 0; i < HistoryCount; i++) {
      if (i) json += ',';
      json += JsonInt(History_Get(i).*field);
    }
  };

  addFloat("temperature", &HistoryPoint::temperature, 1);
  addFloat("humidity", &HistoryPoint::humidity, 1);
  addFloat("pressure", &HistoryPoint::pressure, 1);
  addInt("co2", &HistoryPoint::co2);
  addInt("pm1", &HistoryPoint::pm1);
  addInt("pm25", &HistoryPoint::pm25);
  addInt("pm10", &HistoryPoint::pm10);
  json += "]}";

  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json", json);
}

// Поиск сетей для окна «Wi-Fi»: /wifi/scan?start=1 — начать поиск, /wifi/scan — узнать результат.
// Именно start=1: параметр без значения (?start) веб-сервер ESP32 отбрасывает, и поиск бы не запускался.
// Поиск идёт в фоне (~3 с), страница спрашивает раз в секунду. Ответ: {"scanning":true} | {"failed":true} |
// {"nets":[{"s":"имя","r":-60,"l":1},...]} — без повторов имён, от сильного сигнала к слабому, l — с паролем.
void WebServer_HandleScan() {
  if (server.hasArg("start")) {
    int r = WiFi_StartScan();
    server.send(200, "application/json", r == WIFI_SCAN_FAILED ? "{\"failed\":true}" : "{\"scanning\":true}");
    return;
  }
  int n = WiFi.scanComplete();
  if (n == WIFI_SCAN_RUNNING) { server.send(200, "application/json", "{\"scanning\":true}"); return; }
  if (n < 0) { server.send(200, "application/json", "{\"failed\":true}"); return; }

  const uint8_t MAX_NETS = 20;
  int16_t idx[MAX_NETS];
  uint8_t count = 0;
  for (int i = 0; i < n; i++) {
    String ssid = WiFi.SSID(i);
    if (!ssid.length()) continue;  // скрытая сеть
    int same = -1;
    for (uint8_t k = 0; k < count; k++) if (WiFi.SSID(idx[k]) == ssid) same = k;
    if (same >= 0) {
      if (WiFi.RSSI(i) > WiFi.RSSI(idx[same])) idx[same] = i;
    } else if (count < MAX_NETS) {
      idx[count++] = i;
    }
  }
  // сортировка по силе сигнала (вставками — сетей немного)
  for (uint8_t a = 1; a < count; a++)
    for (uint8_t b = a; b > 0 && WiFi.RSSI(idx[b]) > WiFi.RSSI(idx[b - 1]); b--) {
      int16_t t = idx[b]; idx[b] = idx[b - 1]; idx[b - 1] = t;
    }

  String json = "{\"nets\":[";
  for (uint8_t k = 0; k < count; k++) {
    if (k) json += ',';
    json += "{\"s\":" + JsonStr(WiFi.SSID(idx[k])) + ",\"r\":" + String(WiFi.RSSI(idx[k])) +
            ",\"l\":" + (WiFi.encryptionType(idx[k]) == WIFI_AUTH_OPEN ? "0" : "1") + "}";
  }
  json += "]}";
  WiFi.scanDelete();
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json", json);
}

// Сохранение домашней сети со страницы: POST /wifi, поля ssid и pass (пустой пароль — открытая сеть)
// или forget=1 — забыть сеть (AirBox остаётся только точкой доступа)
void WebServer_HandleWifi() {
  if (server.hasArg("forget")) {
    WiFi_SetCreds("", "");
    server.send(200, "text/plain", "forgotten");
    return;
  }
  String ssid = server.arg("ssid"), pass = server.arg("pass");
  if (ssid.length() < 1 || ssid.length() > 32 || (pass.length() && (pass.length() < 8 || pass.length() > 63))) {
    server.send(400, "text/plain", "bad ssid or password");
    return;
  }
  WiFi_SetCreds(ssid, pass);
  server.send(200, "text/plain", "saved");
}

// Настройки (окно «Настройки»): без секретов — токен и пароль точки странице не отдаются
static String SettingsJson() {
  SharedLock lock;
  String s = "{\"tz\":" + JsonStr(Tz_Posix);
  s += ",\"ap\":" + JsonStr(AP_SSID);
  s += ",\"tg\":{\"token\":" + String(Tg_Token.length() ? "true" : "false");
  s += ",\"chat\":\"" + String((long long)Tg_AllowedChat) + "\"";
  s += ",\"st\":" + String(TG_Status) + "}}";
  return s;
}

void WebServer_HandleGetSettings() {
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json", SettingsJson());
}

// POST /settings меняет только переданные поля: tz | apPass | tgToken + tgChat | tgOff=1. В ответ — настройки.
void WebServer_HandlePostSettings() {
  String err;
  if (server.hasArg("tz")) {
    String tz = server.arg("tz");
    tz.trim();
    if (!Settings_SetTimezone(tz)) err = "bad timezone";
  }
  if (!err.length() && server.hasArg("apPass")) {
    if (!Settings_SetApPassword(server.arg("apPass"))) err = "AP password: 8-63 characters";
  }
  if (!err.length() && (server.hasArg("tgToken") || server.hasArg("tgChat") || server.hasArg("tgOff"))) {
    bool off = server.hasArg("tgOff");
    String token = off ? String("") : server.arg("tgToken");
    token.trim();
    String oldToken;
    int64_t oldChat;
    { SharedLock lock; oldToken = Tg_Token; oldChat = Tg_AllowedChat; }
    if (!off && !token.length()) token = oldToken;  // поле пустое — токен не меняем
    String chatStr = server.arg("tgChat");
    chatStr.trim();
    int64_t chat = server.hasArg("tgChat") ? (int64_t)strtoll(chatStr.c_str(), nullptr, 10) : oldChat;
    bool tokenOk = !token.length() || (token.indexOf(':') > 0 && token.length() >= 30 && token.length() <= 64);
    if (!tokenOk) err = "bad token";
    else Settings_SetTelegram(token, chat);
  }
  if (err.length()) { server.send(400, "text/plain", err); return; }
  WebServer_HandleGetSettings();
}

void WebServer_Start() {
  server.on("/", HTTP_GET, []() {
    server.sendHeader("Cache-Control", "no-cache");  // после «Да» браузер обязательно возьмёт новую страницу
    // Сжатая страница: втрое меньше данных по Wi-Fi. gzip понимают все браузеры, распаковывают сами.
    server.sendHeader("Content-Encoding", "gzip");
    server.send_P(200, "text/html; charset=utf-8", (const char*)INDEX_HTML_GZ, INDEX_HTML_GZ_LEN);
  });
  server.on("/data", HTTP_GET, WebServer_HandleData);
  server.on("/history", HTTP_GET, WebServer_HandleHistory);
  // кнопка «Установить» на странице: установка начнётся в loop(), плата перезагрузится
  server.on("/fw/update", HTTP_POST, []() {
    bool ok = FWUpdate_Request();
    server.send(ok ? 202 : 409, "text/plain", ok ? "installing" : "no update");
  });
  server.on("/wifi/scan", HTTP_GET, WebServer_HandleScan);
  server.on("/wifi", HTTP_POST, WebServer_HandleWifi);
  server.on("/settings", HTTP_GET, WebServer_HandleGetSettings);
  server.on("/settings", HTTP_POST, WebServer_HandlePostSettings);
  // Чужой адрес (проверка интернета телефоном: /generate_204, /hotspot-detect.html и т. п.) — переадресация на панель.
  // Так телефон после подключения к «AirBox» сам открывает страницу. Неизвестный путь на нашем адресе — 404.
  server.onNotFound([]() {
    String host = server.hostHeader();
    int colon = host.indexOf(':');
    if (colon >= 0) host = host.substring(0, colon);
    bool ours = host == WiFi.softAPIP().toString() || host == WiFi.localIP().toString() ||
                host.equalsIgnoreCase(HOSTNAME) || host.equalsIgnoreCase(HOSTNAME ".local");
    if (!ours) {
      server.sendHeader("Location", "http://" + WiFi.softAPIP().toString() + "/");
      server.send(302, "text/plain", "");
      return;
    }
    server.send(404, "text/plain", "Not found");
  });
  server.begin();
  Serial.println("Web server: http://" HOSTNAME ".local (http://192.168.4.1 in the AirBox network)");
}

void WebServer_Handle() {
  server.handleClient();
}
