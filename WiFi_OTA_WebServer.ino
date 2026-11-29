// WiFi (точка доступа AirBox + подключение к домашней сети), OTA-обновление и веб-страница
WebServer server(80);
bool STA_WasConnected = false;

// Домашняя сеть: имя и пароль хранятся в энергонезависимой памяти (Preferences "airbox": staSsid / staPass).
// Пока их не вводили на странице — берутся STA_SSID / STA_PASSWORD из secrets.h.
String STA_Ssid, STA_Pass;
unsigned long STA_ApplyAt = 0;  // != 0 — через сколько переподключиться к новой сети (после ответа странице)

void WiFi_LoadCreds() {
  Preferences prefs;
  prefs.begin("airbox", false);
  STA_Ssid = prefs.isKey("staSsid") ? prefs.getString("staSsid") : String(STA_SSID);
  STA_Pass = prefs.isKey("staPass") ? prefs.getString("staPass") : String(STA_PASSWORD);
  prefs.end();
}

void WiFi_Connect() {
  STA_WasConnected = false;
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
  prefs.begin("airbox", false);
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

void WiFi_Start() {
  WiFi.mode(WIFI_AP_STA);
  WiFi.softAP(AP_SSID, AP_PASSWORD);
  Serial.print("AP \"" AP_SSID "\" started, IP: ");
  Serial.println(WiFi.softAPIP());

  // Подключение к домашней сети не блокирует запуск: AirBox и страница работают и без неё
  WiFi.setAutoReconnect(true);
  WiFi_LoadCreds();
  WiFi_Connect();
}

void WiFi_Handle() {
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
// Порт "airbox" появится в Arduino IDE (Tools -> Port -> Network). Работает и в сети AirBox (192.168.4.1),
// и в домашней сети.
void OTA_Start() {
  ArduinoOTA.setHostname(OTA_HOSTNAME);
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

  ArduinoOTA.begin();  // также запускает mDNS: http://airbox.local
  MDNS.addService("http", "tcp", 80);
}

///////////////////////// Веб-сервер /////////////////////////
// HTML страницы — в index_html.h

// Версия страницы = контрольная сумма её HTML (FNV-1a). Меняется только при изменении index_html.h.
// Страница запоминает версию из первого ответа /data; если после OTA пришла другая — предлагает обновиться.
uint32_t PageVersion = 0;

static uint32_t PageHash(const char* s) {
  uint32_t h = 2166136261UL;
  while (*s) {
    h ^= (uint8_t)*s++;
    h *= 16777619UL;
  }
  return h;
}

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

// Поиск сетей для окна «Wi-Fi»: /wifi/scan?start — начать поиск, /wifi/scan — узнать результат.
// Поиск идёт в фоне (~3 с), страница спрашивает раз в секунду. Ответ: {"scanning":true} | {"failed":true} |
// {"nets":[{"s":"имя","r":-60,"l":1},...]} — без повторов имён, от сильного сигнала к слабому, l — с паролем.
void WebServer_HandleScan() {
  if (server.hasArg("start")) {
    WiFi.scanDelete();
    int r = WiFi.scanNetworks(true);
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
void WebServer_HandleWifi() {
  String ssid = server.arg("ssid"), pass = server.arg("pass");
  if (ssid.length() < 1 || ssid.length() > 32 || (pass.length() && (pass.length() < 8 || pass.length() > 63))) {
    server.send(400, "text/plain", "bad ssid or password");
    return;
  }
  WiFi_SetCreds(ssid, pass);
  server.send(200, "text/plain", "saved");
}

void WebServer_Start() {
  PageVersion = PageHash(INDEX_HTML);
  server.on("/", HTTP_GET, []() {
    server.sendHeader("Cache-Control", "no-cache");  // после «Да» браузер обязательно возьмёт новую страницу
    server.send_P(200, "text/html; charset=utf-8", INDEX_HTML);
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
  server.onNotFound([]() { server.send(404, "text/plain", "Not found"); });
  server.begin();
  Serial.println("Web server: http://192.168.4.1");
}

void WebServer_Handle() {
  server.handleClient();
}
