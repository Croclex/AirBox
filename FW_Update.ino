// Обновление прошивки с GitHub Releases («спросить перед установкой»).
//
// Как выпустить новую версию:
//   1. Увеличьте FW_VERSION в MeteoStation_ESP32_C6.ino (например "1.0.1").
//   2. Arduino IDE: Sketch -> Export Compiled Binary. В папке build/... появится MeteoStation_ESP32_C6.ino.bin.
//   3. На GitHub в репозитории GH_REPO: Releases -> Draft a new release, тег "v1.0.1",
//      прикрепите файл MeteoStation_ESP32_C6.ino.bin -> Publish release.
// Плата проверяет последний релиз раз в 6 часов (и через минуту после подключения к домашней сети).
// Нашла версию новее — сообщает в Telegram и на веб-странице; ставит только после /update или кнопки «Установить».
//
// Репозиторий должен быть публичным. Сертификаты GitHub проверяются встроенным набором корневых сертификатов.

const unsigned long FW_CHECK_PERIOD      = 6UL * 3600UL * 1000UL;  // 6 часов
const unsigned long FW_FIRST_CHECK_DELAY = 60000UL;                // первая проверка — через минуту после старта

String FW_LatestVersion = "";  // версия новее текущей, найденная на GitHub; "" — обновлений нет
String FW_LatestUrl     = "";  // ссылка на .bin этой версии
String FW_State         = "";  // "" | "installing" | "failed" — для веб-страницы
bool   FW_InstallRequested = false;  // установку запускаем из loop(), а не из обработчика запроса

static bool FW_RepoConfigured() {
  return strlen(GH_REPO) > 0 && strstr(GH_REPO, "your-login") == nullptr;
}

// "v1.2.3" / "1.2.3" -> сравнение по числам. >0 — a новее b
static int FW_Compare(const String& a, const String& b) {
  int va[3] = { 0, 0, 0 }, vb[3] = { 0, 0, 0 };
  const char* sa = a.c_str();
  const char* sb = b.c_str();
  if (*sa == 'v' || *sa == 'V') sa++;
  if (*sb == 'v' || *sb == 'V') sb++;
  sscanf(sa, "%d.%d.%d", &va[0], &va[1], &va[2]);
  sscanf(sb, "%d.%d.%d", &vb[0], &vb[1], &vb[2]);
  for (int i = 0; i < 3; i++)
    if (va[i] != vb[i]) return va[i] - vb[i];
  return 0;
}

static String FW_StripV(const String& tag) {
  return (tag.startsWith("v") || tag.startsWith("V")) ? tag.substring(1) : tag;
}

void FWUpdate_Start() {
  // Если перед перезагрузкой ставили новую версию — сообщим в Telegram, получилось ли
  Preferences prefs;
  prefs.begin("airbox", false);
  String pending = prefs.getString("fwPending", "");
  if (pending.length()) {
    prefs.remove("fwPending");
    TGBot_Notify(pending == FW_VERSION ? String("✅ Прошивка обновлена до v" FW_VERSION)
                                       : "⚠️ Обновление до v" + pending + " не применилось, работает v" FW_VERSION);
  }
  prefs.end();
  Serial.println("Firmware v" FW_VERSION);
  if (!FW_RepoConfigured()) Serial.println("Firmware update: set GH_REPO in secrets.h to enable");
}

// Запрос последнего релиза. true — запрос удался (обновление может и не найтись)
bool FWUpdate_Check() {
  if (!FW_RepoConfigured() || WiFi.status() != WL_CONNECTED) return false;

  NetworkClientSecure client;
  client.useBuiltinCACertBundle();
  HTTPClient http;
  http.setUserAgent("AirBox");  // GitHub API без User-Agent отвечает 403
  http.setTimeout(10000);
  if (!http.begin(client, "https://api.github.com/repos/" GH_REPO "/releases/latest")) return false;
  http.addHeader("Accept", "application/vnd.github+json");
  int code = http.GET();
  if (code != HTTP_CODE_OK) {
    Serial.printf("Firmware check: HTTP %d\n", code);
    http.end();
    return false;
  }
  String body = http.getString();
  http.end();

  // из ответа (десятки КБ) берём только тег и файлы релиза
  StaticJsonDocument<128> filter;
  filter["tag_name"] = true;
  filter["assets"][0]["name"] = true;
  filter["assets"][0]["browser_download_url"] = true;
  DynamicJsonDocument doc(4096);
  if (deserializeJson(doc, body, DeserializationOption::Filter(filter))) {
    Serial.println("Firmware check: bad JSON");
    return false;
  }

  String tag = doc["tag_name"] | "";
  String url = "";
  for (JsonObject a : doc["assets"].as<JsonArray>()) {
    String name = a["name"] | "";
    // прошивка приложения, а не полный образ / загрузчик / таблица разделов
    if (name.endsWith(".bin") && name.indexOf("merged") < 0 && name.indexOf("bootloader") < 0 && name.indexOf("partitions") < 0) {
      url = a["browser_download_url"] | "";
      break;
    }
  }

  if (tag.length() && url.length() && FW_Compare(tag, FW_VERSION) > 0) {
    String ver = FW_StripV(tag);
    if (ver != FW_LatestVersion) {  // сообщаем об одной версии один раз
      FW_LatestVersion = ver;
      FW_LatestUrl = url;
      Serial.println("Firmware update available: v" + ver);
      TGBot_Notify("🆕 Доступна прошивка v" + ver + " (сейчас v" FW_VERSION ").\n/update — установить");
    }
  } else {
    FW_LatestVersion = "";
    FW_LatestUrl = "";
  }
  return true;
}

// Скачивает и ставит FW_LatestUrl; при успехе плата перезагружается (возврата нет)
void FWUpdate_Install() {
  if (FW_LatestUrl.length() == 0) return;
  FW_State = "installing";
  Serial.println("Firmware update: installing v" + FW_LatestVersion);
  TGBot_Notify("⏳ Устанавливаю прошивку v" + FW_LatestVersion + ", AirBox перезагрузится");
  TGBot_Flush();  // сообщение — до начала загрузки: после неё сразу перезагрузка

  Preferences prefs;
  prefs.begin("airbox", false);
  prefs.putString("fwPending", FW_LatestVersion);
  prefs.end();

  NetworkClientSecure client;
  client.useBuiltinCACertBundle();
  httpUpdate.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);  // github.com -> objects.githubusercontent.com
  httpUpdate.rebootOnUpdate(true);
  httpUpdate.onProgress([](int done, int total) {
    static int lastPct = -1;
    int pct = total > 0 ? done * 100 / total : 0;
    if (pct / 10 != lastPct / 10) Serial.printf("Firmware update: %d%%\n", pct);
    lastPct = pct;
  });

  t_httpUpdate_return r = httpUpdate.update(client, FW_LatestUrl);

  // сюда попадаем только при ошибке
  prefs.begin("airbox", false);
  prefs.remove("fwPending");
  prefs.end();
  FW_State = "failed";
  String err = r == HTTP_UPDATE_NO_UPDATES ? String("no update") : httpUpdate.getLastErrorString();
  Serial.println("Firmware update failed: " + err);
  TGBot_Notify("❌ Не удалось установить v" + FW_LatestVersion + ": " + err);
}

// Вызывать в loop()
void FWUpdate_Handle() {
  static unsigned long lastCheck = 0;
  if (FW_InstallRequested) {
    FW_InstallRequested = false;
    FWUpdate_Install();
    return;
  }
  if (WiFi.status() != WL_CONNECTED) return;
  bool due = lastCheck == 0 ? millis() > FW_FIRST_CHECK_DELAY : millis() - lastCheck >= FW_CHECK_PERIOD;
  if (!due) return;
  lastCheck = millis();
  FWUpdate_Check();
}

// Запрос установки (Telegram /update или кнопка на странице). false — ставить нечего
bool FWUpdate_Request() {
  if (FW_LatestVersion.length() == 0 || FW_State == "installing") return false;
  FW_InstallRequested = true;
  return true;
}
