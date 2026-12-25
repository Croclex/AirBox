#!/usr/bin/env python3
"""Достаёт страницу из index_html.h и пишет:
  ../index_html_gz.h       — страница, сжатая gzip, для прошивки (плата отдаёт её с Content-Encoding: gzip).
                             Запускать после КАЖДОЙ правки index_html.h, иначе в прошивку попадёт старая страница.
  ../index.html            — страница как есть (без данных: «нет связи»)
  co2_<ppm>.html           — та же страница с подставленными показаниями, CO2 задан жёстко.
  pm25_<мкг>.html          — CO2 в норме, повышен PM2.5.
  fw_update.html           — на GitHub «найдена» прошивка FW_NEW: плашка «Доступна прошивка».
                             Кнопка «Установить» работает: после подтверждения плашка показывает установку.
Запуск: python3 preview/make_preview.py  (из папки скетча или из preview/)
"""
import gzip, json, math, os

HERE = os.path.dirname(os.path.abspath(__file__))
SKETCH = os.path.dirname(HERE)
CO2_VALUES = [700, 1400, 2200]  # зелёная, жёлтая и красная зона шкалы CO2
PM25_VALUES = [20, 60]          # жёлтая и красная зона PM2.5 при нормальном CO2
FW_NEW = "1.0.1"                # версия «новой прошивки» для fw_update.html
# сети, которые «находит» поиск в окне Wi-Fi (s — имя, r — сигнал, l — с паролем)
NETS = [{"s": "MyHome", "r": -48, "l": 1}, {"s": "MyHome_5G", "r": -63, "l": 1},
        {"s": "Cafe Free", "r": -71, "l": 0}, {"s": "TP-Link_3A9F", "r": -80, "l": 1}]

src = open(os.path.join(SKETCH, 'index_html.h'), encoding='utf-8').read()
html = src[src.index('R"HTML(') + 7:src.index(')HTML"')]
open(os.path.join(SKETCH, 'index.html'), 'w', encoding='utf-8').write(html)


def write_gz_header():
    raw = html.encode('utf-8')
    gz = gzip.compress(raw, compresslevel=9, mtime=0)  # mtime=0 — одинаковый результат при одинаковой странице
    h = 2166136261  # FNV-1a, как PageHash в прошивке раньше: версия страницы для /data
    for b in raw:
        h = ((h ^ b) * 16777619) & 0xFFFFFFFF
    rows = [', '.join('0x%02x' % b for b in gz[i:i + 20]) for i in range(0, len(gz), 20)]
    out = ('#pragma once\n'
           '// СГЕНЕРИРОВАНО preview/make_preview.py из index_html.h — не править вручную.\n'
           '// Страница, сжатая gzip: %d байт вместо %d. Браузер распаковывает её сам.\n'
           '#include <pgmspace.h>\n\n'
           '#define INDEX_HTML_VERSION 0x%08xUL  // контрольная сумма несжатой страницы (FNV-1a)\n'
           'const size_t INDEX_HTML_GZ_LEN = %d;\n'
           'const uint8_t INDEX_HTML_GZ[] PROGMEM = {\n  %s\n};\n') % (len(gz), len(raw), h, len(gz), ',\n  '.join(rows))
    open(os.path.join(SKETCH, 'index_html_gz.h'), 'w', encoding='utf-8').write(out)
    return len(gz), len(raw)


gz_len, raw_len = write_gz_header()

N = 40  # точек истории, как HISTORY_SIZE в прошивке
times = ['%02d:%02d' % (14, 20 + i * 15 // 60) for i in range(N)]


def fake(co2, pm25=7):
    data = {"time": times[-1] + " 11 Nov 2026", "temperature": 23.4, "humidity": 41, "pressure": 741.2,
            "co2": co2, "pm1": 5, "pm25": pm25, "pm10": 20,
            "cpu": 7.4, "cpuMHz": 160, "heapUsed": 112640, "heapTotal": 327680,
            "flashUsed": 1426300, "flashTotal": 1966080,
            "fw": "1.0.0", "fwNew": None, "fwState": "",
            "sta": "MyHome", "staSt": "ok", "staIp": "192.168.1.42", "tgSt": 2}
    hist = {"time": times,
            "temperature": [round(23.2 + 0.2 * math.sin(i / 5), 1) for i in range(N)],
            "humidity": [round(40.5 + 0.5 * math.sin(i / 7), 1) for i in range(N)],
            "pressure": [741.2] * N,
            # CO2 плавно подходит к заданному значению — последняя точка равна co2
            "co2": [round(co2 - 150 * (N - 1 - i) / (N - 1) + 20 * math.sin(i / 2) * (i < N - 1)) for i in range(N)],
            "pm1": [5] * N, "pm25": [round(pm25 + math.sin(i / 3)) for i in range(N)], "pm10": [20] * N}
    return data, hist


def write_page(name, title, note, data, hist):
    # Подменяет fetch: GET /data и /history — тестовые данные, POST /fw/update — «установка началась»,
    # /wifi/scan — список сетей через ~1.5 с (поиск запускает только ?start=…, как на плате), POST /wifi — «подключаюсь», через 3 с «подключено» (forget=1 — забыть),
    # GET/POST /settings — настройки (часовой пояс, точка доступа, Telegram), POST меняет переданные поля
    mock = ('<script>/* ПРЕДПРОСМОТР: %s, данные подставлены вместо запросов к плате */\n'
            '(function(){const D=%s,H=%s,N=%s,S=%s;let scanAt=0;\n'
            'const J=v=>new Response(JSON.stringify(v),{headers:{"Content-Type":"application/json"}});\n'
            'window.fetch=async(u,o)=>{u=String(u);\n'
            ' if(u.startsWith("/wifi/scan")){if(/[?&]start=/.test(u))scanAt=Date.now();else if(!scanAt)return J({failed:true});'
            'return J(Date.now()-scanAt<1500?{scanning:true}:{nets:N})}\n'
            ' if(u==="/settings"){if(o&&o.method==="POST"){const p=new URLSearchParams(o.body);'
            'if(p.has("tz"))S.tz=p.get("tz");if(p.has("tgOff")){S.tg.token=false;D.tgSt=0}'
            'else if(p.has("tgChat")){S.tg.chat=p.get("tgChat");if(p.get("tgToken"))S.tg.token=true;D.tgSt=1;'
            'setTimeout(()=>{D.tgSt=2},3000)}}S.tg.st=D.tgSt;return J(S)}\n'
            ' if(u==="/wifi"&&new URLSearchParams(o.body).has("forget")){D.sta="";D.staSt="none";D.staIp="";return new Response("forgotten")}\n'
            ' if(u==="/wifi"){const p=new URLSearchParams(o.body);D.sta=p.get("ssid");D.staSt="connecting";D.staIp="";'
            'setTimeout(()=>{D.staSt="ok";D.staIp="192.168.1.57"},3000);return new Response("saved")}\n'
            ' if(o&&o.method==="POST"){D.fwState="installing";return new Response("installing",{status:202})}\n'
            ' return J(u.startsWith("/history")?H:D)};})();</script>\n'
            % (note, json.dumps(data), json.dumps(hist), json.dumps(NETS, ensure_ascii=False), json.dumps(SETTINGS)))
    i = html.index('<script>')  # до первого скрипта страницы
    page = html[:i] + mock + html[i:]
    page = page.replace('<title>AirBox</title>', '<title>AirBox · %s</title>' % title, 1)
    open(os.path.join(HERE, name), 'w', encoding='utf-8').write(page)
    return 'preview/' + name


# настройки платы для окна «Настройки» (токен и пароль точки плата не отдаёт)
SETTINGS = {"tz": "<+04>-4", "ap": "AirBox", "tg": {"token": True, "chat": "0", "st": 2}}

written = []
for co2 in CO2_VALUES:
    data, hist = fake(co2)
    written.append(write_page('co2_%d.html' % co2, 'CO2 %d' % co2, 'CO2 = %d ppm' % co2, data, hist))

for pm in PM25_VALUES:  # CO2 в норме, фон меняет только PM2.5
    data, hist = fake(700, pm)
    written.append(write_page('pm25_%d.html' % pm, 'PM2.5 %d' % pm, 'PM2.5 = %d мкг/м³' % pm, data, hist))

data, hist = fake(900)
data["fwNew"] = FW_NEW
written.append(write_page('fw_update.html', 'обновление', 'доступна прошивка v' + FW_NEW, data, hist))

print('index_html_gz.h (%d -> %d bytes), index.html + ' % (raw_len, gz_len) + ', '.join(written))
