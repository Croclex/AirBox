// Обновление прошивки с GitHub Releases («спросить перед установкой»).
//
// Как выпустить новую версию:
//   1. Увеличьте FW_VERSION в config.h (например "1.0.2").
//   2. Arduino IDE: Sketch -> Export Compiled Binary. В папке build/... появится AirBox.ino.bin.
//   3. На GitHub в репозитории GH_REPO: Releases -> Draft a new release, тег "v1.0.1",
//      прикрепите файл AirBox.ino.bin -> Publish release.
// Плата проверяет последний релиз через 5 с после подключения к домашней сети, дальше раз в 6 часов.
// Нашла версию новее — сообщает в Telegram и на веб-странице; ставит только после /update или кнопки «Установить».
//
// Репозиторий должен быть публичным. Сертификаты GitHub проверяются встроенным набором корневых сертификатов.

// Версия прошивки (FW_VERSION) и периоды проверки — в config.h

String FW_LatestVersion = "";  // версия новее текущей, найденная на GitHub; "" — обновлений нет
String FW_LatestUrl     = "";  // ссылка на .bin этой версии
String FW_State         = "";  // "" | "installing" | "failed" — для веб-страницы
volatile bool FW_InstallRequested = false;  // установку запускает сетевая задача, а не обработчик запроса
// FW_LatestVersion / FW_LatestUrl / FW_State читает и страница (loop()) — менять и читать только под SharedLock

static bool FW_RepoConfigured() {
  return strlen(GH_REPO) > 0 && strstr(GH_REPO, "your-login") == nullptr;
}

// Номер версии из тега: всё до первой цифры отбрасывается ("v1.2.3", "v.1.2.3", "V 1.2.3" -> "1.2.3")
static String FW_StripV(const String& tag) {
  for (unsigned int i = 0; i < tag.length(); i++)
    if (isDigit(tag[i])) return tag.substring(i);
  return "";
}

// Сравнение версий по числам. >0 — a новее b
static int FW_Compare(const String& a, const String& b) {
  int va[3] = { 0, 0, 0 }, vb[3] = { 0, 0, 0 };
  sscanf(FW_StripV(a).c_str(), "%d.%d.%d", &va[0], &va[1], &va[2]);
  sscanf(FW_StripV(b).c_str(), "%d.%d.%d", &vb[0], &vb[1], &vb[2]);
  for (int i = 0; i < 3; i++)
    if (va[i] != vb[i]) return va[i] - vb[i];
  return 0;
}

void FWUpdate_Start() {
  // Если перед перезагрузкой ставили новую версию — сообщим в Telegram, получилось ли
  Preferences prefs;
  prefs.begin(NVS_NAMESPACE, false);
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

// Запрос последнего релиза. true — запрос удался (обновление может и не найтись).
// notify — сообщить о новой версии в Telegram. При проверке по команде бота (/version, /update)
// не нужно: бот и так ответит, иначе придут два сообщения об одном и том же.
bool FWUpdate_Check(bool notify) {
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
    bool isNew;
    {
      SharedLock lock;
      isNew = ver != FW_LatestVersion;  // сообщаем об одной версии один раз
      FW_LatestVersion = ver;
      FW_LatestUrl = url;
    }
    if (isNew) {
      Serial.println("Firmware update available: v" + ver);
      if (notify) TGBot_Notify("🆕 Доступна прошивка v" + ver + " (сейчас v" FW_VERSION ").\n/update — установить");
    }
  } else {
    SharedLock lock;
    FW_LatestVersion = "";
    FW_LatestUrl = "";
  }
  return true;
}

static volatile int FW_Done = 0, FW_Total = 0;  // прогресс загрузки, байт — для текста ошибки

// Понятный текст ошибки установки. Своя расшифровка, потому что httpUpdate.getLastErrorString() почти
// всегда пишет «Update error: Aborted»: после сбоя ядро вызывает Update.abort(), и тот затирает настоящую причину.
static String FW_ErrorText(int code) {
  if (code < 0) return httpUpdate.getLastErrorString();  // ошибки HTTP (нет связи, 404 и т.п.) так не затираются
  String progress = FW_Total > 0 ? " (скачано " + String(FW_Done / 1024) + " из " + String(FW_Total / 1024) + " КБ)" : String("");
  switch (code) {
    case UPDATE_ERROR_STREAM:     return "загрузка оборвалась: данные перестали приходить" + progress;
    case UPDATE_ERROR_WRITE:      return "ошибка записи во флеш" + progress;
    case UPDATE_ERROR_ERASE:      return "ошибка стирания флеша";
    case UPDATE_ERROR_READ:       return "ошибка чтения флеша";
    case UPDATE_ERROR_SPACE:      return "прошивка не помещается в раздел";
    case UPDATE_ERROR_SIZE:       return "неверный размер файла";
    case UPDATE_ERROR_MAGIC_BYTE: return "файл не похож на прошивку ESP32";
    case UPDATE_ERROR_ACTIVATE:   return "не удалось переключиться на новую прошивку";
    case UPDATE_ERROR_NO_PARTITION: return "нет раздела для обновления (нужна схема разделов с OTA)";
    case UPDATE_ERROR_ABORT:      return "загрузка прервана" + progress;
    default:                      return "ошибка обновления " + String(code) + progress;
  }
}

// Скачивает и ставит FW_LatestUrl; при успехе плата перезагружается (возврата нет)
void FWUpdate_Install() {
  String ver, url;
  {
    SharedLock lock;
    ver = FW_LatestVersion;
    url = FW_LatestUrl;
    FW_State = url.length() ? "installing" : "";
  }
  if (url.length() == 0) return;
  Serial.println("Firmware update: installing v" + ver);
  TGBot_Notify("⏳ Устанавливаю прошивку v" + ver + ", AirBox перезагрузится");
  TGBot_Flush();  // сообщение — до начала загрузки: после неё сразу перезагрузка

  Preferences prefs;
  prefs.begin(NVS_NAMESPACE, false);
  prefs.putString("fwPending", ver);
  prefs.end();

  httpUpdate.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);  // github.com -> release-assets.githubusercontent.com
  httpUpdate.rebootOnUpdate(true);
  httpUpdate.onProgress([](int done, int total) {
    int pct = total > 0 ? done * 100 / total : 0;
    if (FW_Total == 0 || pct / 10 != FW_Done * 10 / FW_Total) Serial.printf("Firmware update: %d%%\n", pct);
    FW_Done = done;
    FW_Total = total;
  });

  // При слабом Wi-Fi загрузка 1,5 МБ может оборваться посередине — тогда пробуем ещё раз (каждый раз с начала)
  String err;
  for (int attempt = 1; attempt <= FW_INSTALL_ATTEMPTS; attempt++) {
    FW_Done = FW_Total = 0;
    NetworkClientSecure client;
    client.useBuiltinCACertBundle();
    t_httpUpdate_return r = httpUpdate.update(client, url);  // при успехе плата перезагружается и сюда не возвращается
    if (r == HTTP_UPDATE_NO_UPDATES) { err = "no update"; break; }
    err = FW_ErrorText(httpUpdate.getLastError());
    Serial.printf("Firmware update: attempt %d/%d failed: %s\n", attempt, FW_INSTALL_ATTEMPTS, err.c_str());
    // повторять имеет смысл только обрыв связи; ошибка записи во флеш или неверный файл повтором не лечатся
    bool network = httpUpdate.getLastError() < 0 || httpUpdate.getLastError() == UPDATE_ERROR_STREAM;
    if (!network || attempt == FW_INSTALL_ATTEMPTS) break;
    delay(3000);
  }

  // сюда попадаем только при ошибке
  prefs.begin(NVS_NAMESPACE, false);
  prefs.remove("fwPending");
  prefs.end();
  { SharedLock lock; FW_State = "failed"; }
  Serial.println("Firmware update failed: " + err);
  TGBot_Notify("❌ Не удалось установить v" + ver + ": " + err);
}

// Вызывает сетевая задача (NetTask.ino)
// Первая проверка — вскоре после подключения к домашней сети (пауза: сразу после получения IP сеть ещё не готова),
// дальше раз в FW_CHECK_PERIOD. Неудачная проверка повторяется через FW_RETRY_PERIOD.
void FWUpdate_Handle() {
  static unsigned long wifiUpAt = 0;   // когда подключились к домашней сети; 0 — не подключены
  static unsigned long lastCheck = 0;  // время последней попытки; 0 — ещё не проверяли
  static bool lastOk = false;          // удалась ли последняя попытка
  if (FW_InstallRequested) {
    FW_InstallRequested = false;
    FWUpdate_Install();
    return;
  }
  if (WiFi.status() != WL_CONNECTED) { wifiUpAt = 0; return; }
  if (wifiUpAt == 0) wifiUpAt = millis();
  if (millis() - wifiUpAt < FW_START_DELAY) return;

  if (lastCheck != 0 && millis() - lastCheck < (lastOk ? FW_CHECK_PERIOD : FW_RETRY_PERIOD)) return;
  lastCheck = millis();
  lastOk = FWUpdate_Check(true);
}

// Запрос установки (Telegram /update или кнопка на странице). false — ставить нечего
bool FWUpdate_Request() {
  SharedLock lock;
  if (FW_LatestVersion.length() == 0 || FW_State == "installing") return false;
  FW_InstallRequested = true;
  FW_State = "installing";  // сразу, а не когда сетевая задача возьмётся: иначе страница ещё видит прошлый "failed"
  return true;
}

bool FWUpdate_Available() {
  SharedLock lock;
  return FW_LatestVersion.length() > 0;
}

bool FWUpdate_Installing() {
  SharedLock lock;
  return FW_State == "installing";
}
