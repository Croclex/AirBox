#pragma once
// Шаблон secrets.h. Скопируйте в secrets.h и впишите свои значения.
// Сам secrets.h в git не попадает (.gitignore) — пароли и токены остаются только у вас.

// Точка доступа, которую раздаёт ESP32-C6 (веб-страница: http://192.168.4.1)
#define AP_SSID       "AirBox"
#define AP_PASSWORD   "change-me-please"   // минимум 8 символов

// Домашняя сеть с интернетом — нужна Telegram-боту и синхронизации времени (NTP).
// Это значения по умолчанию: сеть, введённая на странице (кнопка Wi-Fi), сохраняется в памяти платы и заменяет их.
#define STA_SSID      ""
#define STA_PASSWORD  ""

// Токен Telegram-бота (@BotFather). Пусто — бот выключен.
#define TG_TOKEN      ""

// Пароль для прошивки по воздуху (Arduino IDE спросит его при загрузке через сетевой порт).
// Имя платы в сети (AirBox.local) — HOSTNAME в config.h
#define OTA_PASSWORD  "change-me-please"

// Публичный репозиторий GitHub, в Releases которого выкладываются новые прошивки ("логин/репозиторий").
// Пока стоит заглушка — проверка обновлений выключена.
#define GH_REPO       ""
