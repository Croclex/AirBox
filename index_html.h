#pragma once
// ИСХОДНИК веб-страницы AirBox. В прошивку попадает не этот файл, а сжатый index_html_gz.h:
// после каждой правки запустите  python3 preview/make_preview.py
// Веб-страница AirBox. Значения подгружаются из /data каждые 15 секунд.
// Тема: светлая / тёмная (неон); язык: русский (по умолчанию) / английский — переключатели в заголовке,
// выбор запоминается в браузере.
#include <pgmspace.h>

const char INDEX_HTML[] PROGMEM = R"HTML(<!DOCTYPE html>
<html lang="ru"><head>
<meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>AirBox</title>
<link rel="icon" type="image/png" sizes="32x32" href="data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAACAAAAAgCAYAAABzenr0AAALjUlEQVR42nVXeVSU1xV/YE5Sm6YhbWLtaXOynOY0GnvSLE3anDYxSdu0JienSU1zmsWCTSIuILiAiMKg4IJEUEQWxSgqLgkaUAKI7AKDLDOssg77MsAAw6Iy8973673zYZJ/+sc9s3zve/f37v3d371PeBY4xcoSKbxLpfAxSo/1FdKwqVKaAqokgmoktpklQuskwhskdpHtbpTY2ySx74ZuUXPG3yObdOM1EbR2J1lYvf7+VpNrT4P/delBflz+VpU4hfhviRKrSpVYZ1SeftfV+OYqhWCTQkitwo46hV2NijZX2N+iEEN2oFUhtk3hcLtCfMd3xr8PtenPeE10i/4OG78fQfsYaL+gGjW+oVJ5+hiVWF0mhQsJO99YqbClhhybaXG9olMqfN6scJA2SyAHyZ0Kx7oUjncrnOyRON2rcIatTyKVPk+RpfTwc4kveB2tP8HvkCVaCFy7DiaiQT8g+fP0pUhQ2JWHP52cnRvo1LsJ6f5m/TSJHfoGp8nh+X7gywHgwoCG9EGFS0MKl60KmWSX6XsGGf/P30/0K4STBdP3SPrvZB/t0a0DiaYD7WxwHZYiIT2EP+U8oFohdM45hy6+XXec0g2k9gFfDwL5w/1oH45A3vAMro4CV21AHn0WjCrkk+WN6oA+pn3up2gKiqDokhAE4rFxhcBhhVSKULxFTwmnmDkhNl6Xpq0mPTR8cnZ+nEKY2quheKAAbcPh5EzCNGCErLwPVaM2VE5Mom8wGLW2XtRMaKgkB9WTCmtLnLjrmBPvX3cgtM2JnZ1ObCZb0uF0AVlFlkJ7x3AU6pkP0iQCie2c98gmnUjs/AydOm0IKOszQlXMR2dHIupHujBu/BD1kzdha/AGKp5C2vAwDCMaksclaglAVq8TkZWzWJar4Sc5Gu4tU/jNDQ1hvRKv3XDiiTbp4klcux7t7VRhIqhautjODD9q0U+eP1CLGmsmCsY03OjIxlTnW7g98jQcPY/A2boE9pp/YUN9P+bXAqIZcKdQvz8s0XBbw46CW3g0ZgYBBCS8yYGXyun0BMTQKYmoOnkT59IQRuUpgmu4vglVmx4eJprZkgJZfB+s5nWw978FtAqgnqxcwHJpId76Kh0ii5znSbhftMKNgbRo+D0RL2tMwjg4i/01M4gwzyKm2QnPSgcOEoAc4sFZIuTRTp1rEaQRItQsXSXHjD9D4ckg1uaNAKZeC2xNK4FSAS3bHVr+kxjMXo43ExshYshhwhTcProAt+f2wj2oCO5MvEbgcaqW4Fo7hGc1hbcPC49OosymUGzTK+ZLAsllyuW9hwRLhNWyklGdU1jOE7osIkrxqIaqSWDG+DyQvQhabzY0xwycCpi8DXzT4sAT/7kI8UwUxB8TIZ6NgfgsE+4UflEPzGt04K4IM8S/jfhFWBcKRyRKxhSuUAQuDnB16WXOqil2Uh5YcLjs0ghdNqEssWkw22cxXvgRbo51YEoDpsn7jFNiVkoACrUtg/jZ8vN43j8PL23MxT1LkyD+eRbu6eNwqyNe0AnF4Vb8ck0FrlmdKB3jyJJ+DLKu6ITfxwDCKQ/RzTr7L8wBqLRTOdIpjpsm0HMTaCeGs1mmFHqnFay3FOwODbVdE7jldEJppAXmQSx48yTEG8fhntIHdzPzAlhwdRg5Vgeuj88BGFIu5Yy/A4AjwABOEICLBKCQchVqkrg3chJxZgeK6aU8eimfrIjAldHvalrTMEGAZjR0zygMEiAHxSXsTCPm/zkF4rVkuMc0w71Kr5Il5PAsvVMyFwGWcJZ3bmKuCHAJcgWwjHpfU3DfS7n0G8Dm/EmKjIZEQsuW3CFd+p5KOUyjksrsl8i3SpSRCprohC12iawGG37+AVXJK8fgFlIJNypBUadhAXHsIHEge0gHwKT//PsATtKm5+nBA3unIdYN4b7VzVhsaIQ/lZiPCVhLXXI1MZ0/A0lGDVS64Q16PScTSC7fHJLmcjuweGMxxNvpcHsjFT8MKMWPygkE9ZqniHg5FMWzHAE6UJSLA3XfRYBL0D9rCqu/ssHv4hDE8gI8ElyJF9PG8GK2A+9RXoM7qaaHbuP0tBPnZ4BoAr4qdxSfZPRh/ZVBLI0yYcHaYqxIaadSLMLDvkXURR142awh0KL9HwAuDkh8TSXC5XKDSi24cBJiDdX8u9n4wbvn8NsDVXh+vxG/CsjBo36ZWBSYjXdPVSPWNoVDPWN4dWcBHl+Vg78TgKud0zjeNI2fRjTBP2cIHdMaIifHETxh+zYFCd8nITehLyi3DCCP8mQmxm813oYwWDFvRSEeDKnA3YktEBkDWFg9gRfap/B6nRXPJhnxiH86lmc3I0Y6cdbhBEUa7U4q4ymJb2y3ceXWbTQTAC/rAN4e6CMAml6GbXNCtGNOiFgHuAyv3gHAZbSxGcK7DGJfC368LRsPbziNhT6nMd//Eh5INOFPXXb8wzqFJxPK8WhUCf5W1gXvwTEEjtnhO2JD0PAoTlsm4XW0B5ctt1A0qs8MLESxd5SQpXgPdaakDiahdOWomnQgqIqayEfXsNBQgICL2/G1xYcI5oPqMR9k1m3CurhwPOCVggeP1+HlaQdeaR/Bq1mt1Alb8XF1N2J6bMij//OpL2z4chBprbfgeW4U52i4Yc05QLzbTTOj2FYjXbMAh+RUt16nRruGTbl2zP8kGwGWEMTBH0nYhMThjSQiG1Ch1qAXn6Ksxw/PBSbh7rBSPNZsw1ISpc+UE8H8ab+J7SPTqCfxeoc67FaKbka3wyX3RyxcgjwTEICt32vHx6hjsRwXj2tYnzGFh5NP4h2EYNnUDiw9E4p3MrZh01AAYmd9cRmrEX/dD8+EJFOaCiFCjHA/1YT7C7uwuLofhu4JNFEqG6cc8KrXENIisSHdhvgbDtcQu5eiztEXPH5vNzMjdWby2JRLzcgnfQb3XD6HByejcf++3fj15V14YToCf5kyYIVjC5Zd3IYl/pnwOtuJoCIrAsuGEVo1giOtdlzpn8XOKzdx0taNN8ejcWG8G7k0S67OGEMszQjcCcNpItpGissjGbbW6CPZwRa9Gi4Na1h3gcowLgduaQcwPzYK84cP497+Q3ho7HM8VXUA3ucacYEmp4IxEp8JoIoEyEQd1DxJIxqVcqbFiXMjVrzUmYajg1ZcIgDn+zWXBPNheQDeQtEX642ShkOeTvS8JLZLGho0RF2/iXkfkqJ5J2DejcOY15cE944EPFRwAivTmhFebEdEqR2RxmnEVN1ELA0fh+qdiKXQRvEdgMyrGgiiGeHygF56THTuO3dG882VBGBdmTTRWI7t9MceVxQkjnQoF4gPEjtx119TIXyjIQKp979H9mI8xNIzEMu+od+lECsaaBboot4xSuMV9ZBdJLvRGg0sGh6/RJNWB6dVuojnYn7jnYlYwa+ChlK6mBh8jaTvNJqH1TI5pGshoz1F7A2ldvp2RCX+sLkYT28px+LQGiwKb8CiPW1YFNWDRQeGsPjwGJYkTeHpE7P43VmJ19Opb5TpQ04KKWwiNbHYVv3axnMgp3wDHXpdOY3lnxRLD1o8zlEIcoGgu93ciH6olec3Dcd6gUS6I8R2Agct31ks2SHS9ziyw+QsgfhzpFMfub6YcxzXxu1eH/t21M+Fnk7vW6HG6WrmIbyKpPj0mvJcSx2LQWyp1q9nPLezQHHD4F4R2yJdgysPEgnEk6R2TpVuR+csiYyfsVM+MTvmU3POmXR8/9hEztdXKKwpV56rrtHVbEWhpKalXCA4EnRVA10eXSkJnrsrsk7wJgyIGcyDBBOWo7S/WX5r3N+5wexp1J0ysfl9dsy3L3/al+6hdHLlSf7EymIGkOsUHxdI4UVAVhZJj1Ul0rCWiOlbTsJRQRVCTOW7AysmCweniPsHd1EeqyPqdOPf3Nj4Oa/j9fweX3y41P2M0kSEN3iXKo9Pi12+xMp8p/gfVFmguXqDivQAAAAASUVORK5CYII=">
<link rel="apple-touch-icon" sizes="180x180" href="data:image/jpeg;base64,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">
<script>
// Тема выставляется до отрисовки, чтобы не было вспышки: сохранённый выбор или тема системы
(function(){var t=null;try{t=localStorage.getItem('theme')}catch(e){}
if(t!=='light'&&t!=='dark')t=matchMedia('(prefers-color-scheme: dark)').matches?'dark':'light';
document.documentElement.dataset.theme=t;
// Язык: сохранённый выбор, по умолчанию русский
var l=null;try{l=localStorage.getItem('lang')}catch(e){}
document.documentElement.lang=l==='en'?'en':'ru'})();
</script>
<style>
/* Цвет цифр задаётся RGB-тройкой --c; в тёмной теме им же светятся цифра и её карточка.
   У карточки CO2 скрипт ставит класс ok / warn / danger. */
/* Светлая тема: тёмно-серый текст на белом, без свечения; CO2 — зелёный / жёлтый / красный */
:root{--bg:#f3f5f8;--card:#fff;--text:#333;--muted:#6b7385;--border:#e2e5ea;
 --num:51,51,51;--ok:31,157,85;--warn:240,180,0;--danger:214,32,48}
/* Тёмная тема: белые цифры, CO2 — зелёный / жёлтый / красный; свечение = цвет шрифта */
:root[data-theme=dark]{--bg:#0d1016;--card:#161b24;--text:#e8ebf1;--muted:#8d95a6;
 --num:255,255,255;--ok:57,255,136;--warn:255,214,10;--danger:255,59,71}
.card,.theme{--c:var(--num)}
.card.ok{--c:var(--ok)}
.card.warn{--c:var(--warn)}
.card.danger{--c:var(--danger)}
*{box-sizing:border-box}
/* Карточки и графики — «стекло»: полупрозрачный фон + размытие того, что позади (частицы).
   Тёмная тема: фон карточки на 25% → частицы за ней размыты и чуть притемнены. */
:root{--glass:rgba(255,255,255,.55)}
:root[data-theme=dark]{--glass:rgba(22,27,36,.25)}
:is(.card,.chart,.theme){-webkit-backdrop-filter:blur(3px);backdrop-filter:blur(3px)}
/* Фон страницы по худшему из показаний CO2 и PM (data-air ставит bgSetAir): зелёный / жёлтый / красный
   оттенок; пока данных нет — обычный --bg. Подписи в светлой теме чуть темнее, чтобы читались на цветном. */
:root{--page:var(--bg)}
:root[data-air=ok]{--page:#d8f3e2;--muted:#575e6e}
:root[data-air=warn]{--page:#fdf0c0;--muted:#575e6e}
:root[data-theme=light][data-air=danger]{--page:#c63a32;--text:#2a1214;--muted:#4a2a2c;--glass:rgba(255,255,255,.75);
 --danger:176,16,30;--ok:14,122,62}  /* тревожный красный, не розовый; карточки плотнее, цвета темнее — чтобы читались */
[data-theme=light][data-air=danger] :is(h1,h2,.upd,.ver,#status .err){color:#fff}  /* текст прямо на красном фоне */
:root[data-theme=dark][data-air=ok]{--page:#08261a;--muted:#a3a9b6}
:root[data-theme=dark][data-air=warn]{--page:#2b2406;--muted:#a3a9b6}
:root[data-theme=dark][data-air=danger]{--page:#330c12;--muted:#a3a9b6}
body{margin:0;font-family:-apple-system,system-ui,Segoe UI,Roboto,sans-serif;background:var(--page);color:var(--text);
 transition:background .6s ease,color .3s ease}
main{max-width:720px;margin:0 auto;padding:16px}
/* Шапка: AirBox по центру страницы, кнопки языка и темы — справа (три колонки: пустая | название | кнопки) */
header{display:grid;grid-template-columns:1fr auto 1fr;align-items:center;gap:12px}
.tools{display:flex;gap:8px;grid-column:3;justify-self:end}
h1{margin:8px 0 2px;font-size:1.6rem;grid-column:2;text-align:center}
.theme{width:40px;height:40px;padding:0;border-radius:50%;border:1px solid var(--border);background:var(--glass);color:var(--text);
 display:inline-flex;align-items:center;justify-content:center;  /* значок точно по центру */
 font-size:1.2rem;line-height:1;cursor:pointer;box-shadow:0 1px 3px rgba(0,0,0,.08);transition:transform .2s ease}
.theme:hover{transform:scale(1.08)}
/* Солнце / луна / «文» — SVG, а не символы шрифта: положение не зависит от шрифта и не превращается в эмодзи */
.theme svg{width:20px;height:20px;fill:none;stroke:currentColor;stroke-width:2;stroke-linecap:round;stroke-linejoin:round}
[data-theme=dark] .theme svg{filter:drop-shadow(0 0 4px rgba(var(--c),.8))}
.upd{color:var(--muted);margin-bottom:16px;text-align:center}
h2{font-size:.85rem;text-transform:uppercase;letter-spacing:.06em;color:var(--muted);margin:20px 0 8px}
.grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(150px,1fr));gap:10px}
.card{background:var(--glass);border-radius:14px;padding:14px 16px;border:1px solid var(--border);
 box-shadow:0 1px 3px rgba(0,0,0,.08);transition:transform .2s ease,box-shadow .2s ease}
.card:hover{transform:scale(1.04);box-shadow:0 6px 16px rgba(0,0,0,.12)}
@media(prefers-reduced-motion:reduce){.card,.theme,body{transition:none}.card:hover,.theme:hover{transform:none}}
.lbl{color:var(--muted);font-size:.9rem}
.val{font-size:2rem;font-weight:600;margin-top:4px;font-variant-numeric:tabular-nums}
.num{color:rgb(var(--c))}
/* Тёмная тема: обычные карточки без свечения */
[data-theme=dark] .card{border-color:rgba(255,255,255,.12);box-shadow:0 1px 3px rgba(0,0,0,.4)}
[data-theme=dark] .card:hover{box-shadow:0 6px 16px rgba(0,0,0,.5)}
/* Неон кнопки темы в тёмной теме — цветом её значка (белый) */
[data-theme=dark] .theme{border-color:rgba(var(--c),.35);text-shadow:0 0 6px rgba(var(--c),.8);
 box-shadow:0 0 6px rgba(var(--c),.25),0 0 18px rgba(var(--c),.18),inset 0 0 10px rgba(var(--c),.06)}
[data-theme=dark] .theme:hover{
 box-shadow:0 0 8px rgba(var(--c),.45),0 0 28px rgba(var(--c),.32),inset 0 0 14px rgba(var(--c),.1)}
/* Блик при наведении (как button-4): наклонная полоса проезжает слева направо */
.card,.theme{position:relative;overflow:hidden;--shine:rgba(0,0,0,.03)}
[data-theme=dark] :is(.card,.theme){--shine:rgba(255,255,255,.01)}
.card::after,.theme::after{content:"";position:absolute;top:-50%;left:-75px;width:50px;height:200%;
 background:var(--shine);transform:rotate(35deg);pointer-events:none;
 transition:left 550ms cubic-bezier(.19,1,.22,1)}
.theme::after{width:14px;left:-30px}  /* кнопка маленькая — полоса уже */
.card:hover::after,.theme:hover::after{left:120%}
@media(prefers-reduced-motion:reduce){.card::after,.theme::after{transition:none}}
/* Неон в тёмной теме только у показателей со шкалой (CO2, PM) — цветом шрифта: зелёный / жёлтый / красный */
[data-theme=dark] :is(.card.ok,.card.warn,.card.danger) .num{
 text-shadow:0 0 2px rgba(var(--c),1),0 0 8px rgba(var(--c),.85),0 0 18px rgba(var(--c),.6)}
[data-theme=dark] :is(.card.ok,.card.warn,.card.danger){border-color:rgba(var(--c),.35);
 box-shadow:0 0 6px rgba(var(--c),.25),0 0 18px rgba(var(--c),.18),inset 0 0 10px rgba(var(--c),.06)}
[data-theme=dark] :is(.card.ok,.card.warn,.card.danger):hover{
 box-shadow:0 0 8px rgba(var(--c),.45),0 0 28px rgba(var(--c),.32),inset 0 0 14px rgba(var(--c),.1)}
/* Светлая тема: свечение карточек со шкалой цветом шкалы (у цифр свечения нет) */
[data-theme=light] :is(.card.ok,.card.warn,.card.danger){border-color:rgba(var(--c),.45);
 box-shadow:0 0 6px rgba(var(--c),.3),0 0 16px rgba(var(--c),.2)}
[data-theme=light] :is(.card.ok,.card.warn,.card.danger):hover{
 box-shadow:0 0 8px rgba(var(--c),.45),0 0 24px rgba(var(--c),.3)}
/* Значок «i» на карточках со шкалой и всплывающая подсказка по шкале */
.info{position:absolute;top:10px;right:10px;z-index:1;width:20px;height:20px;padding:0;border-radius:50%;
 border:1.5px solid var(--muted);background:none;color:var(--muted);cursor:help;
 font:italic 700 12px/17px Georgia,'Times New Roman',serif;text-align:center;transition:color .2s,border-color .2s}
.info:hover,.info:focus-visible{color:var(--text);border-color:var(--text);outline:none}
#infotip{position:fixed;z-index:10;max-width:270px;background:var(--card);color:var(--text);
 border:1px solid var(--border);border-radius:10px;padding:10px 12px;font-size:13px;line-height:1.4;
 box-shadow:0 6px 20px rgba(0,0,0,.18);opacity:0;visibility:hidden;pointer-events:none;transition:opacity .15s,visibility .15s}
[data-theme=dark] #infotip{border-color:rgba(255,255,255,.15);box-shadow:0 6px 20px rgba(0,0,0,.6)}
#infotip.on{opacity:1;visibility:visible}
#infotip b{display:block;margin-bottom:2px}
#infotip .row{display:flex;align-items:flex-start;gap:8px;margin-top:4px}
#infotip .sw{width:10px;height:10px;border-radius:50%;flex:none;margin-top:4px}
#infotip .rng{font-variant-numeric:tabular-nums;font-weight:600;white-space:nowrap}
#infotip .note{color:var(--muted);font-size:12px;margin-top:6px}
.unit{font-size:.95rem;font-weight:400;color:var(--muted);margin-left:4px;white-space:nowrap}
.err{color:rgb(var(--danger))}
#status{margin-top:2px}  /* «нет связи с AirBox» — отдельной строкой под временем обновления */
#status:empty{display:none}
/* Система: подпись «занято / всего» и полоска заполнения */
.sub{color:var(--muted);font-size:.85rem;margin-top:2px;font-variant-numeric:tabular-nums}
.bar{height:4px;border-radius:2px;background:var(--grid);margin-top:10px;overflow:hidden}
.bar i{display:block;height:100%;width:0;border-radius:2px;background:rgb(var(--num));transition:width .4s ease}
/* Графики истории */
:root{--grid:#eceef2}
:root[data-theme=dark]{--grid:rgba(255,255,255,.08)}
.charts{display:grid;grid-template-columns:repeat(auto-fit,minmax(300px,1fr));gap:10px}
.chart{background:var(--glass);border-radius:14px;padding:12px 14px 8px;border:1px solid var(--border);
 box-shadow:0 1px 3px rgba(0,0,0,.08);position:relative}
[data-theme=dark] .chart{border-color:rgba(255,255,255,.12);box-shadow:0 1px 3px rgba(0,0,0,.4)}
.chart .lbl b{color:var(--text);font-weight:600}
.chart svg{display:block;width:100%;height:auto;margin-top:6px;touch-action:pan-y}
.chart .ax{fill:var(--muted);font-size:10px;font-variant-numeric:tabular-nums}
.chart .gl{stroke:var(--grid);stroke-width:1}
/* Линия — цветом цифр показаний; у CO2 — цветом шкалы (градиент по высоте, см. drawChart) */
.chart .ln{fill:none;stroke:rgb(var(--num));stroke-width:2;stroke-linejoin:round;stroke-linecap:round}
.chart .dot{fill:rgb(var(--num));stroke:var(--card);stroke-width:2}
.chart .dot.ok{fill:rgb(var(--ok))}.chart .dot.warn{fill:rgb(var(--warn))}.chart .dot.danger{fill:rgb(var(--danger))}
.chart .s-ok{stop-color:rgb(var(--ok))}.chart .s-warn{stop-color:rgb(var(--warn))}.chart .s-danger{stop-color:rgb(var(--danger))}
.chart .thr{stroke-width:1;stroke-dasharray:4 3}
.chart .thr.w{stroke:rgb(var(--warn))}.chart .thr.d{stroke:rgb(var(--danger))}
.chart .cross{stroke:var(--muted);stroke-width:1;stroke-dasharray:2 2}
.chart .empty{fill:var(--muted);font-size:12px}
.tip{position:absolute;pointer-events:none;background:var(--card);color:var(--text);border:1px solid var(--border);
 border-radius:8px;padding:4px 8px;font-size:12px;white-space:nowrap;box-shadow:0 2px 8px rgba(0,0,0,.15);
 transform:translate(-50%,-100%);opacity:0;transition:opacity .15s}
.tip.on{opacity:1}
/* Фон (обе темы): светящиеся частицы поднимаются снизу вверх (частицы создаёт JS).
   Цвет = худший уровень по CO2 и PM, как у фона страницы (data-lv ставит bgSetAir()), на 50% прозрачнее; лишние частицы плавно гаснут (.off) */
#bg{position:fixed;inset:0;z-index:-1;overflow:hidden;pointer-events:none;--pc:var(--num);--pa:.5}
#bg[data-lv=ok]{--pc:var(--ok)}
#bg[data-lv=warn]{--pc:var(--warn)}
#bg[data-lv=danger]{--pc:var(--danger)}
[data-theme=light] #bg[data-lv=danger]{--pc:0,0,0;--pa:.85}  /* на красном фоне — чёрная сажа: красные частицы не видны */
[data-theme=light] #bg[data-lv=danger] .p i{scale:1.5}  /* и крупнее */
/* Красный уровень: фон медленно «дышит» — слой цвета --pulse под частицами проявляется и гаснет (период 2 с).
   Меняется только opacity, это дёшево для браузера. При «уменьшить движение» #bg скрыт целиком — пульсации нет. */
#bg::before{content:"";position:absolute;inset:0;background:var(--pulse,transparent);opacity:0}
#bg[data-lv=danger]{--pulse:#a5211c}
[data-theme=dark] #bg[data-lv=danger]{--pulse:#6b111b}
#bg[data-lv=danger]::before{animation:bg-pulse 2s ease-in-out infinite}
@keyframes bg-pulse{50%{opacity:1}}
#bg .p{position:absolute;top:0;left:0;transform:translateY(-10vh);will-change:transform;transition:opacity 1.5s ease}
#bg .p.off{opacity:0}
#bg .p i{display:block;width:100%;height:100%;border-radius:50%;mix-blend-mode:screen;
 background-image:radial-gradient(rgba(var(--pc),var(--pa)),rgba(var(--pc),var(--pa)) 10%,rgba(var(--pc),0) 56%);
 animation:bg-scale 2s infinite}
[data-theme=light] #bg .p i{mix-blend-mode:normal}  /* «screen» на светлом фоне делает частицы невидимыми */
@keyframes bg-scale{0%,100%{transform:scale3d(.4,.4,1)}50%{transform:scale3d(2.2,2.2,1)}}
@media (prefers-reduced-motion:reduce){#bg{display:none}}
/* Плавная смена языка: всё, что переводится, гаснет на .2 с (класс lang-out ставит JS) */
:is([data-i18n],.lbl,.sub,#status,#time,#fwText){transition:opacity .2s ease}
.lang-out :is([data-i18n],.lbl,.sub,#status,#time,#fwText){opacity:0}  /* дата гаснет вместе с подписью — её сдвиг не заметен */
/* Окна «доступна новая версия страницы / прошивки» */
.dlg{overflow:hidden;border:1px solid var(--border);border-radius:14px;padding:18px 20px 16px;max-width:340px;
 background:var(--card);color:var(--text);box-shadow:0 10px 30px rgba(0,0,0,.25);text-align:center}
/* Пока открыто окно, всё остальное размыто (6px) и чуть затемнено; размытие нарастает за .25 с */
.dlg::backdrop{background:rgba(0,0,0,.35);-webkit-backdrop-filter:blur(6px);backdrop-filter:blur(6px);animation:dlg-in .25s ease}
@keyframes dlg-in{from{-webkit-backdrop-filter:blur(0);backdrop-filter:blur(0);background:rgba(0,0,0,0)}}
/* Плавное закрытие (класс closing ставит closeDlg): окно гаснет и чуть уменьшается, размытие фона уходит */
.dlg.closing{animation:dlg-out .2s ease forwards}
.dlg.closing::backdrop{animation:dlg-bd-out .2s ease forwards}
@keyframes dlg-out{to{opacity:0;transform:scale(.96)}}
@keyframes dlg-bd-out{to{-webkit-backdrop-filter:blur(0);backdrop-filter:blur(0);background:rgba(0,0,0,0)}}
@media(prefers-reduced-motion:reduce){.dlg::backdrop,.dlg.closing,.dlg.closing::backdrop{animation:none}}
[data-theme=dark] .dlg{border-color:rgba(255,255,255,.15);box-shadow:0 10px 30px rgba(0,0,0,.6)}
.dlg p{margin:0 0 16px;font-size:16px}
.dlg .btns{display:flex;gap:10px;justify-content:center}
.dlg button{min-width:90px;padding:8px 16px;border-radius:10px;font:inherit;font-size:15px;cursor:pointer;
 border:1px solid var(--border);background:var(--card);color:var(--text);transition:transform .15s}
.dlg button:hover{transform:scale(1.05)}
.dlg button.yes{background:rgb(var(--num));border-color:rgb(var(--num));color:var(--card)}
.dlg p b{white-space:nowrap}
/* Плашка «доступна прошивка» под шапкой и версия внизу страницы */
.fwbar{display:flex;align-items:center;justify-content:space-between;gap:10px;margin:-4px 0 14px;
 padding:10px 10px 10px 14px;border-radius:14px;border:1.5px solid rgb(var(--ok));background:var(--glass);
 -webkit-backdrop-filter:blur(3px);backdrop-filter:blur(3px);box-shadow:0 1px 3px rgba(0,0,0,.08);font-size:14px}
.fwbar[hidden]{display:none}
.fwbar.err{border-color:rgb(var(--danger))}
[data-theme=dark] .fwbar{box-shadow:0 0 10px rgba(var(--ok),.35)}
[data-theme=dark] .fwbar.err{box-shadow:0 0 10px rgba(var(--danger),.35)}
.fwbar button{flex:none;border:0;border-radius:16px;padding:7px 14px;font:inherit;font-size:14px;font-weight:600;white-space:nowrap;
 cursor:pointer;background:rgb(var(--ok));color:#fff;transition:transform .15s}
[data-theme=dark] .fwbar button{color:var(--bg)}
.fwbar button:hover{transform:scale(1.05)}
/* Блик на кнопке «Установить»: светлая полоса проходит слева направо при наведении и при нажатии (класс tap) */
.fwbar button{position:relative;overflow:hidden}
.fwbar button::after{content:"";position:absolute;top:-50%;left:-40px;width:22px;height:200%;pointer-events:none;
 background:rgba(255,255,255,.55);transform:rotate(35deg);transition:left 600ms cubic-bezier(.19,1,.22,1)}
.fwbar button:hover::after{left:120%}
.fwbar button.tap::after{animation:fw-shine 600ms cubic-bezier(.19,1,.22,1)}
@keyframes fw-shine{from{left:-40px}to{left:120%}}
@media(prefers-reduced-motion:reduce){.fwbar button::after{display:none}}
.fwbar button[hidden]{display:none}
/* Идёт установка: вместо надписи на кнопке крутится круг (до перезагрузки платы или ошибки) */
.fwbar button{--spin:#fff}
[data-theme=dark] .fwbar button{--spin:var(--bg)}
.fwbar button.busy{color:transparent;cursor:default;pointer-events:none}
.fwbar button.busy:hover{transform:none}
.fwbar button.busy::before{content:"";position:absolute;inset:0;margin:auto;width:16px;height:16px;box-sizing:border-box;
 border-radius:50%;border:2.5px solid var(--spin);border-right-color:transparent;animation:fw-spin .8s linear infinite}
@keyframes fw-spin{to{transform:rotate(360deg)}}
@media(prefers-reduced-motion:reduce){.fwbar button.busy::before{animation-duration:2s}}
/* Окна настроек: «Настройки» и вложенные (домашняя сеть, Telegram-бот, точка доступа) */
.theme.off svg{stroke:rgb(var(--warn))}  /* шестерёнка жёлтая: нет домашней сети или бот не отвечает */
.dlg.form{width:min(360px,calc(100vw - 32px));max-width:none;text-align:left}
.dlg.form h3{margin:0 0 4px;font-size:17px;text-align:center}
.wst{text-align:center;color:var(--muted);font-size:14px;margin:0 0 14px!important;min-height:1.3em}
.wst.ok{color:rgb(var(--ok))}.wst.bad{color:rgb(var(--danger))}
.fld{margin-bottom:12px}
.fld>span{display:block;font-size:13px;color:var(--muted);margin-bottom:4px}
.fld .row{display:flex;gap:6px}
.dlg.form input{flex:1;min-width:0;padding:8px 10px;border-radius:10px;border:1px solid var(--border);
 background:var(--bg);color:var(--text);font:inherit;font-size:15px}
.dlg.form input:focus{outline:2px solid rgb(var(--num));outline-offset:-1px}
.dlg.form .ico{min-width:0;width:38px;padding:0;display:inline-flex;align-items:center;justify-content:center}
.dlg.form .ico svg{width:18px;height:18px;fill:none;stroke:currentColor;stroke-width:2;stroke-linecap:round;stroke-linejoin:round}
.dlg.form .ico.spin svg{animation:w-spin 1s linear infinite}
@keyframes w-spin{to{transform:rotate(360deg)}}
.nets{list-style:none;margin:6px 0 0;padding:0;max-height:168px;overflow-y:auto;border-radius:10px;border:1px solid var(--border)}
.nets:empty{display:none}
.nets li{display:flex;align-items:center;gap:8px;padding:7px 10px;cursor:pointer;font-size:14px}
.nets li+li{border-top:1px solid var(--border)}
.nets li:hover,.nets li.sel{background:rgba(var(--num),.12)}
.nets li b{flex:1;font-weight:400;overflow:hidden;text-overflow:ellipsis;white-space:nowrap}
.nets li i{font-style:normal;color:var(--muted);font-size:12px}
.nets .msg{cursor:default;color:var(--muted)}
.hint{font-size:12px!important;color:var(--muted);margin:0 0 14px!important}
.warnbox{font-size:12px!important;color:rgb(var(--warn));margin:0 0 14px!important}
.forget{display:block;margin:12px auto 0;padding:6px 10px;border:0!important;background:none!important;
 color:rgb(var(--danger))!important;font-weight:600;font-size:14px!important;min-width:0!important}
.forget[hidden]{display:none}
.srows{display:flex;flex-direction:column;margin:8px 0 14px}
.srow{display:flex;align-items:center;gap:12px;padding:11px 4px;border:0;border-bottom:1px solid var(--border);
 background:none;color:var(--text);font:inherit;text-align:left;width:100%}
button.srow{cursor:pointer;border-radius:0;min-width:0;padding:11px 4px;border:0;border-bottom:1px solid var(--border);
 background:none;color:var(--text);font-size:inherit;transition:background .15s}
button.srow:hover{background:rgba(var(--num),.08);transform:none}
.srow:last-child{border-bottom:0}
.srow .si{flex:none;width:34px;height:34px;border-radius:50%;display:grid;place-items:center;background:rgba(var(--num),.14);color:rgb(var(--num))}
.srow .si svg{width:18px;height:18px;fill:none;stroke:currentColor;stroke-width:2;stroke-linecap:round;stroke-linejoin:round}
.srow .sx{flex:1;min-width:0;display:flex;flex-direction:column;gap:1px}
.srow .sx b{font-size:15px;font-weight:600}
.srow .sx span{font-size:13px;color:var(--muted);white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.srow .sx span.ok{color:rgb(var(--ok))}.srow .sx span.bad{color:rgb(var(--danger))}.srow .sx span.warn{color:rgb(var(--warn))}
.srow .chev{flex:none;color:var(--muted);font-size:20px;line-height:1}
.srow select{flex:none;max-width:52%;padding:8px 10px;border-radius:10px;border:1px solid var(--border);background:var(--bg);color:var(--text);font:inherit;font-size:14px}
.tzhint{font-size:12px;color:var(--muted);margin:-4px 4px 8px 50px}
.tzhint[hidden]{display:none}
.tzhint button{border:0;background:none;padding:0;min-width:0;color:rgb(var(--num));font:inherit;font-weight:600;cursor:pointer}
.ver{text-align:center;color:var(--muted);font-size:12px;margin-top:18px}
.toast{position:fixed;left:50%;bottom:28px;z-index:20;transform:translateX(-50%) translateY(20px);opacity:0;pointer-events:none;
 padding:10px 18px;border-radius:20px;font-size:14px;background:var(--text);color:var(--bg);transition:.25s}
.toast.show{opacity:1;transform:translateX(-50%)}
.toast.err{background:rgb(var(--danger));color:#fff}
</style></head><body><div id="bg" aria-hidden="true"></div>
<main>
<header>
 <h1>AirBox</h1>
 <div class="tools">
  <button class="theme" id="setBtn" type="button" data-i18n-aria="setTitle" aria-label="Настройки"><svg viewBox="0 0 24 24" aria-hidden="true"><circle cx="12" cy="12" r="3"/><path d="M19.4 15a1.65 1.65 0 0 0 .33 1.82l.06.06a2 2 0 1 1-2.83 2.83l-.06-.06a1.65 1.65 0 0 0-1.82-.33 1.65 1.65 0 0 0-1 1.51V21a2 2 0 1 1-4 0v-.09A1.65 1.65 0 0 0 9 19.4a1.65 1.65 0 0 0-1.82.33l-.06.06a2 2 0 1 1-2.83-2.83l.06-.06A1.65 1.65 0 0 0 4.68 15a1.65 1.65 0 0 0-1.51-1H3a2 2 0 1 1 0-4h.09A1.65 1.65 0 0 0 4.6 9a1.65 1.65 0 0 0-.33-1.82l-.06-.06a2 2 0 1 1 2.83-2.83l.06.06A1.65 1.65 0 0 0 9 4.68a1.65 1.65 0 0 0 1-1.51V3a2 2 0 1 1 4 0v.09a1.65 1.65 0 0 0 1 1.51 1.65 1.65 0 0 0 1.82-.33l.06-.06a2 2 0 1 1 2.83 2.83l-.06.06A1.65 1.65 0 0 0 19.4 9a1.65 1.65 0 0 0 1.51 1H21a2 2 0 1 1 0 4h-.09a1.65 1.65 0 0 0-1.51 1z"/></svg></button>
  <button class="theme lang" id="lang" type="button"><svg viewBox="0 0 24 24" aria-hidden="true"><circle cx="12" cy="12" r="10"/><path d="M2 12h20M12 2a15.3 15.3 0 0 1 4 10 15.3 15.3 0 0 1-4 10 15.3 15.3 0 0 1-4-10 15.3 15.3 0 0 1 4-10z"/></svg></button>
  <button class="theme" id="theme" type="button" data-i18n-aria="themeAria" aria-label="Переключить тему"></button>
 </div>
</header>
<div class="upd"><span data-i18n="upd">Обновлено:</span> <b id="time">--</b><div id="status"></div></div>
<div class="fwbar" id="fwBar" hidden><span id="fwText"></span><button id="fwBtn" type="button" data-i18n="install">Установить</button></div>

<h2 data-i18n="air">Воздух</h2>
<div class="grid">
 <div class="card"><div class="lbl">CO₂</div><div class="val"><span class="num" id="co2">—</span><span class="unit">ppm</span></div></div>
 <div class="card"><div class="lbl">PM1.0</div><div class="val"><span class="num" id="pm1">—</span><span class="unit" data-i18n="ugm3">мкг/м³</span></div></div>
 <div class="card"><div class="lbl">PM2.5</div><div class="val"><span class="num" id="pm25">—</span><span class="unit" data-i18n="ugm3">мкг/м³</span></div></div>
 <div class="card"><div class="lbl">PM10</div><div class="val"><span class="num" id="pm10">—</span><span class="unit" data-i18n="ugm3">мкг/м³</span></div></div>
</div>

<h2 data-i18n="climate">Климат</h2>
<div class="grid">
 <div class="card"><div class="lbl" data-i18n="temp">Температура</div><div class="val"><span class="num" id="t">—</span><span class="unit">°C</span></div></div>
 <div class="card"><div class="lbl" data-i18n="hum">Влажность</div><div class="val"><span class="num" id="h">—</span><span class="unit">%</span></div></div>
 <div class="card"><div class="lbl" data-i18n="press">Давление</div><div class="val"><span class="num" id="p">—</span><span class="unit" data-i18n="mmhg">мм рт. ст.</span></div></div>
</div>

<h2 data-i18n="history">История · последние 10 минут</h2>
<div class="charts" id="charts"></div>

<h2 data-i18n="system">Система</h2>
<div class="grid">
 <div class="card"><div class="lbl" data-i18n="cpu">Процессор</div><div class="val"><span class="num" id="cpu">—</span><span class="unit">%</span></div>
  <div class="sub" id="cpuSub">&nbsp;</div><div class="bar"><i id="cpuBar"></i></div></div>
 <div class="card"><div class="lbl" data-i18n="ram">Оперативная память</div><div class="val"><span class="num" id="ram">—</span><span class="unit">%</span></div>
  <div class="sub" id="ramSub">&nbsp;</div><div class="bar"><i id="ramBar"></i></div></div>
 <div class="card"><div class="lbl" data-i18n="flash">Флеш · прошивка</div><div class="val"><span class="num" id="flash">—</span><span class="unit">%</span></div>
  <div class="sub" id="flashSub">&nbsp;</div><div class="bar"><i id="flashBar"></i></div></div>
</div>
<div class="ver" id="fwVer"></div>
</main>
<dialog class="dlg" id="newver"><p data-i18n="newVer">Доступна новая версия, обновить?</p>
 <div class="btns"><button class="yes" id="nvYes" type="button" data-i18n="yes">Да</button><button id="nvNo" type="button" data-i18n="no">Нет</button></div></dialog>
<dialog class="dlg form" id="wifiDlg"><form id="wifiForm" autocomplete="off" novalidate>
 <h3 data-i18n="wifiTitle">Домашняя сеть Wi-Fi</h3>
 <p class="wst" id="wifiSt"></p>
 <div class="fld"><span data-i18n="wifiSsid">Сеть</span>
  <div class="row"><input id="wifiSsid" maxlength="32" autocapitalize="off" spellcheck="false">
   <button class="ico" id="wifiScan" type="button" data-i18n-aria="wifiScan" aria-label="Найти сети"><svg viewBox="0 0 24 24" aria-hidden="true"><path d="M21 12a9 9 0 1 1-2.64-6.36M21 3v6h-6"/></svg></button></div>
  <ul class="nets" id="wifiNets"></ul></div>
 <div class="fld"><span data-i18n="wifiPass">Пароль</span>
  <div class="row"><input id="wifiPass" type="password" maxlength="63" autocapitalize="off" spellcheck="false">
   <button class="ico" id="wifiEye" type="button" data-i18n-aria="wifiShow" aria-label="Показать пароль"><svg viewBox="0 0 24 24" aria-hidden="true"><path d="M1 12s4-8 11-8 11 8 11 8-4 8-11 8-11-8-11-8z"/><circle cx="12" cy="12" r="3"/></svg></button></div></div>
 <p class="hint" data-i18n="wifiHint">Сохраняется в памяти AirBox. Если страница открыта через домашнюю сеть, после смены связь может пропасть — тогда подключитесь к сети «AirBox» (192.168.4.1).</p>
 <div class="btns"><button class="yes" type="submit" data-i18n="save">Сохранить</button><button id="wifiCancel" type="button" data-i18n="cancel">Отмена</button></div>
 <button class="forget" id="wifiForget" type="button" data-i18n="wifiForget">Забыть сеть</button>
</form></dialog>
<dialog class="dlg form" id="setDlg">
 <h3 data-i18n="setTitle">Настройки</h3>
 <div class="srows">
  <button class="srow" id="rowWifi" type="button"><span class="si"><svg viewBox="0 0 24 24" aria-hidden="true"><path d="M5 12.55a11 11 0 0 1 14.08 0M1.42 9a16 16 0 0 1 21.16 0M8.53 16.11a6 6 0 0 1 6.95 0M12 20h.01"/></svg></span>
   <span class="sx"><b data-i18n="setWifi">Домашняя сеть</b><span id="rowWifiSt"></span></span><span class="chev">›</span></button>
  <button class="srow" id="rowTg" type="button"><span class="si"><svg viewBox="0 0 24 24" aria-hidden="true"><path d="M21.5 4.5 2.8 11.7c-.8.3-.8 1.4 0 1.7l4.6 1.6 1.8 5.5c.2.7 1.1.9 1.6.4l2.6-2.5 4.7 3.5c.6.4 1.4.1 1.6-.6L23 5.8c.2-.9-.7-1.6-1.5-1.3zM9.5 14.6l8.6-7.4-6.9 8.8"/></svg></span>
   <span class="sx"><b data-i18n="setTg">Telegram-бот</b><span id="rowTgSt"></span></span><span class="chev">›</span></button>
  <button class="srow" id="rowAp" type="button"><span class="si"><svg viewBox="0 0 24 24" aria-hidden="true"><path d="M12 20v-6"/><circle cx="12" cy="12" r="2"/><path d="M16.24 7.76a6 6 0 0 1 0 8.49M7.76 16.24a6 6 0 0 1 0-8.49M19.07 4.93a10 10 0 0 1 0 14.14M4.93 19.07a10 10 0 0 1 0-14.14"/></svg></span>
   <span class="sx"><b data-i18n="setAp">Точка доступа</b><span id="rowApSt"></span></span><span class="chev">›</span></button>
  <div class="srow"><span class="si"><svg viewBox="0 0 24 24" aria-hidden="true"><circle cx="12" cy="12" r="9"/><path d="M12 7v5l3 2"/></svg></span>
   <span class="sx"><b data-i18n="setTz">Часовой пояс</b><span id="rowTzSt"></span></span><select id="tzSel" data-i18n-aria="setTz" aria-label="Часовой пояс"></select></div>
  <div class="tzhint" id="tzHint" hidden></div>
 </div>
 <div class="btns"><button id="setClose" type="button" data-i18n="close">Закрыть</button></div>
</dialog>
<dialog class="dlg form" id="tgDlg"><form id="tgForm" autocomplete="off" novalidate>
 <h3 data-i18n="setTg">Telegram-бот</h3>
 <p class="wst" id="tgSt"></p>
 <div class="fld"><span data-i18n="tgToken">Токен бота</span>
  <div class="row"><input id="tgToken" type="password" maxlength="64" autocapitalize="off" spellcheck="false" autocomplete="off">
   <button class="ico" id="tgEye" type="button" data-i18n-aria="tgShow" aria-label="Показать токен"><svg viewBox="0 0 24 24" aria-hidden="true"><path d="M1 12s4-8 11-8 11 8 11 8-4 8-11 8-11-8-11-8z"/><circle cx="12" cy="12" r="3"/></svg></button></div></div>
 <div class="fld"><span data-i18n="tgChat">ID чата (0 — отвечать всем)</span>
  <div class="row"><input id="tgChat" inputmode="numeric" maxlength="20" autocapitalize="off" spellcheck="false"></div></div>
 <p class="hint" data-i18n="tgHint">Токен выдаёт @BotFather в Telegram. Свой ID чата можно узнать у @userinfobot.</p>
 <div class="btns"><button class="yes" type="submit" data-i18n="save">Сохранить</button><button id="tgCancel" type="button" data-i18n="cancel">Отмена</button></div>
 <button class="forget" id="tgOff" type="button" data-i18n="tgOffBtn">Выключить бота</button>
</form></dialog>
<dialog class="dlg form" id="apDlg"><form id="apForm" autocomplete="off" novalidate>
 <h3 data-i18n="setAp">Точка доступа</h3>
 <p class="wst" id="apSsid"></p>
 <div class="fld"><span data-i18n="apNewPass">Новый пароль</span>
  <div class="row"><input id="apPass" type="password" maxlength="63" autocapitalize="off" spellcheck="false" autocomplete="new-password">
   <button class="ico" id="apEye" type="button" data-i18n-aria="wifiShow" aria-label="Показать пароль"><svg viewBox="0 0 24 24" aria-hidden="true"><path d="M1 12s4-8 11-8 11 8 11 8-4 8-11 8-11-8-11-8z"/><circle cx="12" cy="12" r="3"/></svg></button></div></div>
 <p class="warnbox" id="apWarn"></p>
 <div class="btns"><button class="yes" type="submit" data-i18n="save">Сохранить</button><button id="apCancel" type="button" data-i18n="cancel">Отмена</button></div>
</form></dialog>
<div class="toast" id="toast" role="status"></div>
<script>
// Перевод: русский (по умолчанию) и английский. Элементы с data-i18n / data-i18n-aria берут текст отсюда.
const I18N={
  ru:{upd:'Обновлено:',air:'Воздух',climate:'Климат',history:'История · последние 10 минут',system:'Система',
      temp:'Температура',hum:'Влажность',press:'Давление',cpu:'Процессор',ram:'Оперативная память',flash:'Флеш · прошивка',
      ugm3:'мкг/м³',mmhg:'мм рт. ст.',themeAria:'Переключить тему',light:'Светлая тема',dark:'Тёмная тема',
      lang:'Switch to English',offline:'нет связи с AirBox',noData:'Нет данных',noDataLow:'нет данных',
      historyAria:'история',howTo:'Как читать шкалу',upTo:'до',from:'от',of:'из',kb:'КБ',mb:'МБ',mhz:'МГц',
      newVer:'Доступна новая версия, обновить?',yes:'Да',no:'Нет',
      install:'Установить',fwNew:'Доступна прошивка v%s',fwInstalling:'Устанавливаю v%s, AirBox перезагрузится…',
      fwFailed:'Не удалось установить v%s',fwConfirm:'Установить прошивку v%s? AirBox перезагрузится.',
      fwErr:'Не удалось начать установку',
      wifiTitle:'Домашняя сеть Wi-Fi',wifiSsid:'Сеть',wifiPass:'Пароль',wifiScan:'Найти сети',wifiShow:'Показать пароль',
      wifiHint:'Сохраняется в памяти AirBox. Если страница открыта через домашнюю сеть, после смены связь может пропасть — тогда подключитесь к сети «AirBox» (192.168.4.1).',
      save:'Сохранить',cancel:'Отмена',wifiOk:'Подключено к «%s» · %ip',wifiConnecting:'Подключаюсь к «%s»…',
      wifiNoSsid:'Сеть «%s» не найдена',wifiFail:'Не удалось подключиться к «%s» — проверьте пароль',wifiNone:'Сеть не задана',
      wifiScanning:'Ищу сети…',wifiScanFail:'Не удалось найти сети — введите имя вручную',wifiEmpty:'Сетей не найдено',
      wifiBadSsid:'Введите имя сети',wifiBadPass:'Пароль — от 8 до 63 символов (или пустой для открытой сети)',
      wifiSaved:'Сохранено, подключаюсь к «%s»',wifiErr:'Не удалось сохранить',
      wifiForget:'Забыть сеть',wifiForgot:'Сеть забыта',
      wifiForgetQ:'Забыть сеть «%s»? AirBox останется только точкой доступа: без синхронизации времени, Telegram и обновлений, пока не зададите сеть снова.',
      setTitle:'Настройки',setWifi:'Домашняя сеть',setTg:'Telegram-бот',setAp:'Точка доступа',setTz:'Часовой пояс',
      close:'Закрыть',setSaved:'Сохранено',
      tgOk:'На связи',tgConnecting:'Подключается…',tgBad:'Неверный токен',tgNoNet:'Нет связи с Telegram',tgOff:'Бот выключен',
      tgToken:'Токен бота',tgChat:'ID чата (0 — отвечать всем)',tgKeep:'оставьте пустым, чтобы не менять',tgShow:'Показать токен',
      tgHint:'Токен выдаёт @BotFather в Telegram. Свой ID чата можно узнать у @userinfobot.',tgOffBtn:'Выключить бота',
      tgOffQ:'Выключить Telegram-бота? Уведомления и команды перестанут работать.',tgBadToken:'Токен выглядит так: 123456789:AAE…',
      tgBadChat:'ID чата — это число',tgNeedToken:'Введите токен бота',tgSavedOff:'Бот выключен',
      apSsid:'Сеть «%s»',apNewPass:'Новый пароль',apBad:'Пароль — от 8 до 63 символов',
      apWarn:'После сохранения AirBox перезапустит точку доступа: устройства, подключённые к «%s», отключатся. Подключитесь заново с новым паролем.',
      apSaved:'Пароль изменён. Подключитесь к «%s» с новым паролем',
      tzCustom:'Другой: %s',tzPhone:'На телефоне: %s.',tzApply:'Применить'},
  en:{upd:'Updated:',air:'Air',climate:'Climate',history:'History · last 10 minutes',system:'System',
      temp:'Temperature',hum:'Humidity',press:'Pressure',cpu:'CPU',ram:'RAM',flash:'Flash · firmware',
      ugm3:'µg/m³',mmhg:'mmHg',themeAria:'Toggle theme',light:'Light theme',dark:'Dark theme',
      lang:'Переключить на русский',offline:'no connection to AirBox',noData:'No data',noDataLow:'no data',
      historyAria:'history',howTo:'How to read the scale',upTo:'up to',from:'from',of:'of',kb:'KB',mb:'MB',mhz:'MHz',
      newVer:'A new version is available. Reload?',yes:'Yes',no:'No',
      install:'Install',fwNew:'Firmware v%s is available',fwInstalling:'Installing v%s, AirBox will restart…',
      fwFailed:'Update to v%s failed',fwConfirm:'Install firmware v%s? AirBox will restart.',
      fwErr:'Could not start the update',
      wifiTitle:'Home Wi-Fi network',wifiSsid:'Network',wifiPass:'Password',wifiScan:'Find networks',wifiShow:'Show password',
      wifiHint:'Stored in AirBox memory. If this page is open over the home network, the connection may drop after the change — then join the “AirBox” network (192.168.4.1).',
      save:'Save',cancel:'Cancel',wifiOk:'Connected to “%s” · %ip',wifiConnecting:'Connecting to “%s”…',
      wifiNoSsid:'Network “%s” not found',wifiFail:'Could not connect to “%s” — check the password',wifiNone:'No network set',
      wifiScanning:'Searching…',wifiScanFail:'Search failed — type the name manually',wifiEmpty:'No networks found',
      wifiBadSsid:'Enter the network name',wifiBadPass:'Password must be 8–63 characters (or empty for an open network)',
      wifiSaved:'Saved, connecting to “%s”',wifiErr:'Could not save',
      wifiForget:'Forget network',wifiForgot:'Network forgotten',
      wifiForgetQ:'Forget “%s”? AirBox will stay an access point only: no time sync, Telegram or updates until you set a network again.',
      setTitle:'Settings',setWifi:'Home Wi-Fi',setTg:'Telegram bot',setAp:'Access point',setTz:'Time zone',
      close:'Close',setSaved:'Saved',
      tgOk:'Connected',tgConnecting:'Connecting…',tgBad:'Invalid token',tgNoNet:'No connection to Telegram',tgOff:'Bot is off',
      tgToken:'Bot token',tgChat:'Chat ID (0 — reply to everyone)',tgKeep:'leave empty to keep the current one',tgShow:'Show token',
      tgHint:'Get a token from @BotFather in Telegram. Your chat ID is shown by @userinfobot.',tgOffBtn:'Turn the bot off',
      tgOffQ:'Turn the Telegram bot off? Notifications and commands will stop.',tgBadToken:'The token looks like 123456789:AAE…',
      tgBadChat:'Chat ID must be a number',tgNeedToken:'Enter the bot token',tgSavedOff:'Bot turned off',
      apSsid:'Network “%s”',apNewPass:'New password',apBad:'Password must be 8–63 characters',
      apWarn:'After saving, AirBox restarts its access point: devices connected to “%s” will disconnect. Reconnect with the new password.',
      apSaved:'Password changed. Reconnect to “%s” with the new password',
      tzCustom:'Other: %s',tzPhone:'Your phone: %s.',tzApply:'Use it'}};
const root=document.documentElement;
const lang=()=>root.lang==='en'?'en':'ru';
const t=k=>I18N[lang()][k];

// Переключатель темы
const btn=document.getElementById('theme');
const ICON_SUN='<svg viewBox="0 0 24 24" aria-hidden="true"><circle cx="12" cy="12" r="4"/>'+
  '<path d="M12 2v2M12 20v2M4.9 4.9l1.4 1.4M17.7 17.7l1.4 1.4M2 12h2M20 12h2M4.9 19.1l1.4-1.4M17.7 6.3l1.4-1.4"/></svg>';
const ICON_MOON='<svg viewBox="0 0 24 24" aria-hidden="true"><path d="M21 12.79A9 9 0 1 1 11.21 3 7 7 0 0 0 21 12.79z"/></svg>';
function showThemeIcon(){
  const dark=root.dataset.theme==='dark';
  btn.innerHTML=dark?ICON_SUN:ICON_MOON;
  btn.title=dark?t('light'):t('dark');
}
btn.addEventListener('click',()=>{
  root.dataset.theme=root.dataset.theme==='dark'?'light':'dark';
  try{localStorage.setItem('theme',root.dataset.theme)}catch(e){}
  showThemeIcon();
});
showThemeIcon();

// Фон: 200 частиц, у каждой свой случайный путь снизу вверх, размер и задержка. Одни и те же в обеих темах.
const bg=document.getElementById('bg'), BG_COUNT=200;
const bgReduce=matchMedia('(prefers-reduced-motion: reduce)').matches;
let bgAnims=null;
const rnd=n=>Math.floor(Math.random()*n)+1;  // 1..n
function bgStart(){
  const f=document.createDocumentFragment(), list=[];
  for(let i=0;i<BG_COUNT;i++){
    const p=document.createElement('div'), c=document.createElement('i'), size=rnd(8)+'px', y=rnd(10)+100;
    p.className='p';p.style.width=p.style.height=size;
    c.style.animationDelay=rnd(4000)+'ms';
    p.appendChild(c);f.appendChild(p);
    list.push([p,[{transform:`translate3d(${rnd(100)}vw,${y}vh,0)`},
                  {transform:`translate3d(${rnd(100)}vw,${-y-rnd(30)}vh,0)`}],
               {duration:28000+rnd(9000),delay:rnd(37000),iterations:Infinity,easing:'linear'}]);
  }
  bg.appendChild(f);
  bgAnims=list.map(([p,kf,opt])=>p.animate(kf,opt));
  bgApply();
}
// Сколько частиц видно — по худшему из показаний CO2 и PM: чистый воздух — BG_MIN, сильно загрязнённый — все.
// До первых данных — половина. Датчики без ответа не учитываются; если молчат все, остаётся прошлое значение.
const BG_MIN=40;
let bgFrac=.5;
// Доля частиц 0…1: CO2 — от 400 до 2000 ppm; PM — от 0, граница жёлтого .44, красного .875 (как у CO2), дальше до 1
function bgShare(key,v){
  if(v===null||v===undefined)return null;
  const [a,b]=SCALES[key];
  const f=key==='co2'?(v-400)/1600:v<=a?.44*v/a:.44+.435*(v-a)/(b-a);
  return Math.min(1,Math.max(0,f));
}
function bgSetCount(d){
  const f=Object.keys(SCALES).map(k=>bgShare(k,d[k])).filter(x=>x!==null);
  if(!f.length)return;
  bgFrac=Math.max(...f);
  bgApply();
}
// Цвет фона страницы и частиц — по худшему из показаний со шкалой (CO2, PM1.0, PM2.5, PM10).
// Датчики без ответа не учитываются; если молчат все — обычный фон.
function bgSetAir(d){
  const lv=Object.keys(SCALES).map(k=>level(k,d[k]));
  const worst=['danger','warn','ok'].find(l=>lv.includes(l))||'';
  bg.dataset.lv=root.dataset.air=worst;
}
function bgApply(){
  const n=Math.round(BG_MIN+bgFrac*(BG_COUNT-BG_MIN));  // 40…200 частиц
  bg.querySelectorAll('.p').forEach((p,i)=>p.classList.toggle('off',i>=n));
}
if(!bgReduce)bgStart();

// Переключатель языка
const langBtn=document.getElementById('lang');
// Смена языка плавная: тексты гаснут (LANG_FADE мс), меняются и снова проявляются
const LANG_FADE=200;
langBtn.addEventListener('click',()=>{
  if(root.classList.contains('lang-out'))return;  // уже идёт смена
  root.classList.add('lang-out');
  // глобус делает полный оборот за время смены языка (гаснут тексты + проявляются)
  if(!bgReduce)langBtn.querySelector('svg').animate([{transform:'rotate(0deg)'},{transform:'rotate(360deg)'}],
    {duration:LANG_FADE*2,easing:'ease-in-out'});
  setTimeout(()=>{
    root.lang=lang()==='en'?'ru':'en';
    try{localStorage.setItem('lang',root.lang)}catch(e){}
    applyLang();
    root.classList.remove('lang-out');
  },LANG_FADE);
});
function applyLang(){
  document.querySelectorAll('[data-i18n]').forEach(e=>e.textContent=t(e.dataset.i18n));
  document.querySelectorAll('[data-i18n-aria]').forEach(e=>e.setAttribute('aria-label',t(e.dataset.i18nAria)));
  langBtn.title=t('lang');langBtn.setAttribute('aria-label',t('lang'));
  showThemeIcon();
  // то, что строится скриптом: заголовки графиков, значки «i», раздел «Система», сами графики
  CHARTS.forEach(chartHeader);
  document.querySelectorAll('.info').forEach(b=>b.setAttribute('aria-label',t('howTo')+': '+INFO[lang()][b.dataset.key].title));
  hideTip();
  if(lastData)showSystem(lastData);
  CHARTS.forEach(drawChart);
  if(document.getElementById('status').textContent)showOffline();
  if(lastData)showWifi(lastData);
  if(typeof renderSettings==='function'&&setDlg.open)renderSettings();
  const nets=document.getElementById('wifiNets');
  if(nets.querySelector('.msg'))nets.innerHTML='';  // сообщение поиска — на старом языке
}

// Показания
const fmt=(v,d)=>v===null||v===undefined?'—':Number(v).toFixed(d);
let lastData=null;
function showOffline(){document.getElementById('status').innerHTML='<span class="err">'+t('offline')+'</span>'}
// Новая версия страницы: версию из первого ответа /data запоминаем как свою. Если плату обновили (OTA)
// и версия поменялась — спрашиваем. «Нет» — окно закрывается и больше не появляется для этой версии.
const nv=document.getElementById('newver');
let pageVer=null, skipVer=null;
function checkVersion(v){
  if(!v)return;
  if(pageVer===null){pageVer=v;return}
  if(v!==pageVer&&v!==skipVer&&!nv.open){skipVer=v;hideTip();nv.showModal()}  // про одну версию спрашиваем один раз
}
document.getElementById('nvYes').addEventListener('click',()=>location.reload());
// Окна закрываются плавно: класс closing запускает анимацию, через DLG_FADE мс окно закрывается по-настоящему
const DLG_FADE=200;
function closeDlg(d){
  if(!d.open||d.classList.contains('closing'))return;
  if(bgReduce){d.close();return}
  d.classList.add('closing');
  setTimeout(()=>{d.classList.remove('closing');d.close()},DLG_FADE);
}
// Escape тоже закрывает плавно (вместо мгновенного закрытия браузером)
document.querySelectorAll('dialog.dlg').forEach(d=>d.addEventListener('cancel',e=>{e.preventDefault();closeDlg(d)}));
document.getElementById('nvNo').addEventListener('click',()=>closeDlg(nv));

async function update(){
  try{
    const r=await fetch('/data',{cache:'no-store'});
    const d=await r.json();
    lastData=d;
    bgSetCount(d);
    bgSetAir(d);
    checkVersion(d.ver);
    document.getElementById('time').textContent=d.time;
    // показатели со шкалой: цифра + цвет карточки (ok / warn / danger)
    for(const key in SCALES){
      const n=document.getElementById(key), card=n.closest('.card'), lv=level(key,d[key]);
      n.textContent=fmt(d[key],0);
      ['ok','warn','danger'].forEach(c=>card.classList.toggle(c,lv===c));
    }
    document.getElementById('t').textContent=fmt(d.temperature,1);
    document.getElementById('h').textContent=fmt(d.humidity,0);
    document.getElementById('p').textContent=fmt(d.pressure,0);
    showSystem(d);
    document.getElementById('status').textContent='';
    const h=await fetch('/history',{cache:'no-store'});
    hist=await h.json();
    CHARTS.forEach(drawChart);
  }catch(e){
    showOffline();
  }
}

// Система: процент, «занято / всего» и полоска
function showSystem(d){
  const kb=v=>Math.round(v/1024)+' '+t('kb'), mb=v=>(v/1048576).toFixed(2)+' '+t('mb'), of=' '+t('of')+' ';
  const set=(id,pct,sub)=>{
    const ok=pct!==null&&isFinite(pct);
    document.getElementById(id).textContent=ok?pct.toFixed(id==='cpu'?1:0):'—';
    document.getElementById(id+'Sub').textContent=sub;
    document.getElementById(id+'Bar').style.width=(ok?Math.min(100,pct):0)+'%';
  };
  set('cpu',d.cpu,d.cpuMHz?'ESP32-C6 · '+d.cpuMHz+' '+t('mhz'):'');
  set('ram',d.heapTotal?100*d.heapUsed/d.heapTotal:null,d.heapTotal?kb(d.heapUsed)+of+kb(d.heapTotal):'');
  set('flash',d.flashTotal?100*d.flashUsed/d.flashTotal:null,d.flashTotal?mb(d.flashUsed)+of+mb(d.flashTotal):'');
  showFirmware(d);
  showWifi(d);
  if(setDlg.open)renderSettings();
}

// Прошивка: версия, статус и кнопка «Установить». Найдена новее на GitHub — один раз спрашиваем в окне.
const fwBar=document.getElementById('fwBar'), fwBtn=document.getElementById('fwBtn');
let fwInstalling=false, fwFrom=null;
function showFirmware(d){
  // установка закончилась: плата вернулась с другой версией или сообщила об ошибке
  if(fwInstalling&&(d.fwState==='failed'||(d.fw&&d.fw!==fwFrom)))fwInstalling=false;
  document.getElementById('fwVer').textContent=d.fw?'AirBox v'+d.fw:'';
  const st=fwInstalling?'installing':d.fwState;
  if(!d.fwNew&&st!=='installing'){fwBar.hidden=true;return}
  fwBar.hidden=false;
  fwBar.classList.toggle('err',st==='failed');
  document.getElementById('fwText').textContent=
    t(st==='installing'?'fwInstalling':st==='failed'?'fwFailed':'fwNew').replace('%s',d.fwNew||'');
  fwBusy(st==='installing');
}
// кнопка с крутящимся кругом: видно, что нажатие принято и установка идёт
function fwBusy(on){
  fwBtn.classList.toggle('busy',on);fwBtn.disabled=on;
  fwBtn.setAttribute('aria-busy',on?'true':'false');
}
// блик при нажатии (на телефоне наведения нет — блик только так); класс снимаем, когда полоса прошла
fwBtn.addEventListener('pointerdown',()=>{fwBtn.classList.remove('tap');void fwBtn.offsetWidth;fwBtn.classList.add('tap')});
fwBtn.addEventListener('animationend',()=>fwBtn.classList.remove('tap'));
fwBtn.addEventListener('click',async()=>{
  const d=lastData;
  if(!d||!d.fwNew||!confirm(t('fwConfirm').replace('%s',d.fwNew)))return;
  fwBusy(true);  // круг — сразу, ещё до ответа платы
  try{
    const r=await fetch('/fw/update',{method:'POST'});
    if(!r.ok){fwBusy(false);toast(t('fwErr'),true);return}
    // прошлая неудачная попытка ещё числится в данных как failed — она больше не актуальна
    d.fwState='installing';fwInstalling=true;fwFrom=d.fw;showFirmware(d);
    setTimeout(update,1500);  // не ждём 15 с до следующего опроса: свежее состояние с платы сразу
  }catch(e){fwBusy(false);toast(t('offline'),true)}
});
// Wi-Fi: домашняя сеть. Состояние приходит в /data (sta, staSt, staIp), пароль плата не отдаёт.
const setBtn=document.getElementById('setBtn'), wifiDlg=document.getElementById('wifiDlg'),
  wifiSsid=document.getElementById('wifiSsid'), wifiPass=document.getElementById('wifiPass'),
  wifiNets=document.getElementById('wifiNets'), wifiScanBtn=document.getElementById('wifiScan');
const WIFI_TEXT={ok:'wifiOk',connecting:'wifiConnecting',nossid:'wifiNoSsid',fail:'wifiFail',none:'wifiNone'};
function showWifi(d){
  if(!d.staSt)return;  // старая прошивка без Wi-Fi-настроек
  const st=document.getElementById('wifiSt');
  st.textContent=t(WIFI_TEXT[d.staSt]||'wifiConnecting').replace('%s',d.sta||'').replace('%ip',d.staIp||'');
  st.className='wst'+(d.staSt==='ok'?' ok':d.staSt==='nossid'||d.staSt==='fail'?' bad':'');
  const rs=document.getElementById('rowWifiSt');
  rs.textContent=d.staSt==='ok'?'«'+d.sta+'»':st.textContent;
  rs.className=d.staSt==='ok'?'ok':d.staSt==='nossid'||d.staSt==='fail'?'bad':'warn';
  document.getElementById('wifiForget').hidden=!d.sta;
  setBtn.classList.toggle('off',d.staSt!=='ok'||d.tgSt===3||d.tgSt===4);
}
document.getElementById('rowWifi').addEventListener('click',()=>{
  wifiSsid.value=lastData&&lastData.sta||'';
  wifiPass.value='';wifiPass.type='password';
  if(lastData)showWifi(lastData);else document.getElementById('wifiSt').textContent='';
  wifiDlg.showModal();
  wifiScan();
});
document.getElementById('wifiCancel').addEventListener('click',()=>closeDlg(wifiDlg));
document.getElementById('wifiEye').addEventListener('click',()=>{wifiPass.type=wifiPass.type==='password'?'text':'password'});
wifiScanBtn.addEventListener('click',wifiScan);
// Поиск сетей идёт на плате в фоне: запускаем и спрашиваем результат раз в секунду (до 15 раз)
let wifiScanning=false;
async function wifiScan(){
  if(wifiScanning)return;
  wifiScanning=true;wifiScanBtn.classList.add('spin');
  const msg=k=>wifiNets.innerHTML='<li class="msg">'+t(k)+'</li>';
  msg('wifiScanning');
  try{
    let r;
    for(let attempt=0;attempt<2;attempt++){  // не нашлось — одна повторная попытка
      r=await (await fetch('/wifi/scan?start=1',{cache:'no-store'})).json();
      for(let i=0;i<15&&r.scanning;i++){
        await new Promise(res=>setTimeout(res,1000));
        r=await (await fetch('/wifi/scan',{cache:'no-store'})).json();
      }
      if(r.nets&&r.nets.length)break;
    }
    if(!r.nets){msg('wifiScanFail');return}
    if(!r.nets.length){msg('wifiEmpty');return}
    wifiNets.innerHTML='';
    r.nets.forEach(n=>{
      const li=document.createElement('li'), b=document.createElement('b'), i=document.createElement('i');
      b.textContent=n.s;
      i.textContent=(n.l?'🔒 ':'')+(n.r>=-60?'▂▄▆':n.r>=-75?'▂▄':'▂');  // уровень сигнала
      li.append(b,i);li.classList.toggle('sel',n.s===wifiSsid.value);
      li.addEventListener('click',()=>{
        wifiSsid.value=n.s;
        wifiNets.querySelectorAll('li').forEach(x=>x.classList.toggle('sel',x===li));
        wifiPass.value='';wifiPass.focus();
      });
      wifiNets.appendChild(li);
    });
  }catch(e){msg('wifiScanFail')}
  finally{wifiScanning=false;wifiScanBtn.classList.remove('spin')}
}
document.getElementById('wifiForm').addEventListener('submit',async e=>{
  e.preventDefault();
  const ssid=wifiSsid.value.trim(), pass=wifiPass.value;
  if(!ssid){toast(t('wifiBadSsid'),true);wifiSsid.focus();return}
  if(pass&&(pass.length<8||pass.length>63)){toast(t('wifiBadPass'),true);wifiPass.focus();return}
  try{
    const r=await fetch('/wifi',{method:'POST',body:new URLSearchParams({ssid,pass})});
    if(!r.ok){toast(t('wifiErr'),true);return}
    closeDlg(wifiDlg);
    toast(t('wifiSaved').replace('%s',ssid));
    if(lastData){lastData.sta=ssid;lastData.staSt='connecting';lastData.staIp='';showWifi(lastData)}
  }catch(err){toast(t('offline'),true)}
});
document.getElementById('wifiForget').addEventListener('click',async()=>{
  const d=lastData;if(!d||!d.sta||!confirm(t('wifiForgetQ').replace('%s',d.sta)))return;
  try{
    const r=await fetch('/wifi',{method:'POST',body:new URLSearchParams({forget:'1'})});
    if(!r.ok){toast(t('wifiErr'),true);return}
    closeDlg(wifiDlg);toast(t('wifiForgot'));
    d.sta='';d.staSt='none';d.staIp='';showWifi(d);
  }catch(e){toast(t('offline'),true)}
});

// Окно «Настройки» (шестерёнка в шапке). Настройки — GET /settings, изменение — POST /settings (только переданные поля).
// Токен бота и пароль точки плата не отдаёт: известно лишь, задан ли токен.
const setDlg=document.getElementById('setDlg'), tgDlg=document.getElementById('tgDlg'), apDlg=document.getElementById('apDlg');
let settings=null;
// Часовые пояса: IANA (чтобы узнать пояс телефона), POSIX TZ (его понимает ESP32), подписи ru / en
const TZS=[
 ['Europe/Kaliningrad','EET-2','Калининград','Kaliningrad'],['Europe/Moscow','MSK-3','Москва','Moscow'],
 ['Europe/Minsk','<+03>-3','Минск','Minsk'],['Europe/Istanbul','<+03>-3','Стамбул','Istanbul'],
 ['Europe/Samara','<+04>-4','Самара','Samara'],['Asia/Tbilisi','<+04>-4','Тбилиси','Tbilisi'],
 ['Asia/Yerevan','<+04>-4','Ереван','Yerevan'],['Asia/Baku','<+04>-4','Баку','Baku'],['Asia/Dubai','<+04>-4','Дубай','Dubai'],
 ['Asia/Yekaterinburg','<+05>-5','Екатеринбург','Yekaterinburg'],['Asia/Tashkent','<+05>-5','Ташкент','Tashkent'],
 ['Asia/Almaty','<+05>-5','Алматы','Almaty'],['Asia/Omsk','<+06>-6','Омск','Omsk'],
 ['Asia/Novosibirsk','<+07>-7','Новосибирск','Novosibirsk'],['Asia/Krasnoyarsk','<+07>-7','Красноярск','Krasnoyarsk'],
 ['Asia/Irkutsk','<+08>-8','Иркутск','Irkutsk'],['Asia/Yakutsk','<+09>-9','Якутск','Yakutsk'],
 ['Asia/Vladivostok','<+10>-10','Владивосток','Vladivostok'],['Asia/Magadan','<+11>-11','Магадан','Magadan'],
 ['Asia/Kamchatka','<+12>-12','Камчатка','Kamchatka'],['Europe/Kyiv','EET-2EEST,M3.5.0/3,M10.5.0/4','Киев','Kyiv'],
 ['Europe/Berlin','CET-1CEST,M3.5.0,M10.5.0/3','Берлин, Париж','Berlin, Paris'],
 ['Europe/London','GMT0BST,M3.5.0/1,M10.5.0','Лондон','London'],
 ['America/New_York','EST5EDT,M3.2.0,M11.1.0','Нью-Йорк','New York'],['UTC','UTC0','UTC','UTC']];
function tzOffset(posix){const m=/^(?:<[^>]+>|[A-Z]+)([-+]?\d+)/.exec(posix);if(!m)return'';const h=-parseInt(m[1],10);return'UTC'+(h>=0?'+':'')+h}
const tzLabel=e=>e[lang()==='ru'?2:3]+' ('+tzOffset(e[1])+')';
function tgStatusText(st,hasToken){
  if(!hasToken||!st)return t('tgOff');
  return st===2?t('tgOk'):st===3?t('tgBad'):st===4?t('tgNoNet'):t('tgConnecting');
}
const tgClass=(st,hasToken)=>!hasToken?'':st===2?'ok':st===3||st===4?'bad':'warn';
function renderSettings(){
  if(!settings)return;
  const tgSt=lastData&&lastData.tgSt!==undefined?lastData.tgSt:settings.tg.st, rt=document.getElementById('rowTgSt');
  rt.textContent=tgStatusText(tgSt,settings.tg.token);rt.className=tgClass(tgSt,settings.tg.token);
  document.getElementById('rowApSt').textContent='«'+settings.ap+'»';
  // у нескольких городов одно смещение (Самара, Тбилиси, Ереван…): если совпадает с телефоном — показываем его город
  let phone='';try{phone=Intl.DateTimeFormat().resolvedOptions().timeZone}catch(e){}
  const pe=TZS.find(e=>e[0]===phone), hint=document.getElementById('tzHint');
  let pick=pe&&pe[1]===settings.tz?TZS.indexOf(pe):TZS.findIndex(e=>e[1]===settings.tz);
  const sel=document.getElementById('tzSel');
  sel.innerHTML='';
  if(pick<0)sel.add(new Option(t('tzCustom').replace('%s',settings.tz),'custom',true,true));
  TZS.forEach((e,i)=>sel.add(new Option(tzLabel(e),i,false,i===pick)));
  document.getElementById('rowTzSt').textContent=pick>=0?tzOffset(settings.tz):settings.tz;
  // подсказка: пояс телефона, если он из списка и отличается от текущего
  if(pe&&pe[1]!==settings.tz){
    hint.textContent=t('tzPhone').replace('%s',tzLabel(pe))+' ';
    const b=document.createElement('button');b.type='button';b.textContent=t('tzApply');
    b.addEventListener('click',()=>saveSettings({tz:pe[1]}));hint.appendChild(b);hint.hidden=false;
  }else hint.hidden=true;
  if(tgDlg.open)renderTg();
}
async function loadSettings(){
  try{settings=await (await fetch('/settings',{cache:'no-store'})).json();renderSettings()}catch(e){}
}
async function saveSettings(params,okMsg){
  try{
    const r=await fetch('/settings',{method:'POST',body:new URLSearchParams(params)});
    if(!r.ok)throw 0;
    settings=await r.json();renderSettings();toast(okMsg||t('setSaved'));return true;
  }catch(e){toast(t('wifiErr'),true);return false}
}
setBtn.addEventListener('click',()=>{hideTip();renderSettings();setDlg.showModal();loadSettings()});
document.getElementById('setClose').addEventListener('click',()=>closeDlg(setDlg));
document.getElementById('tzSel').addEventListener('change',e=>{const v=e.target.value;if(v!=='custom')saveSettings({tz:TZS[+v][1]})});
const eye=id=>{const p=document.getElementById(id);p.type=p.type==='password'?'text':'password'};

// Telegram-бот: токен (пусто — не менять), разрешённый чат, выключение
function renderTg(){
  const tgSt=lastData&&lastData.tgSt!==undefined?lastData.tgSt:settings.tg.st, st=document.getElementById('tgSt');
  st.textContent=tgStatusText(tgSt,settings.tg.token);
  st.className='wst'+(tgClass(tgSt,settings.tg.token)==='ok'?' ok':tgClass(tgSt,settings.tg.token)==='bad'?' bad':'');
  document.getElementById('tgToken').placeholder=settings.tg.token?t('tgKeep'):'123456789:AAE…';
  document.getElementById('tgOff').hidden=!settings.tg.token;
}
document.getElementById('rowTg').addEventListener('click',()=>{
  if(!settings)return;
  const tk=document.getElementById('tgToken');tk.value='';tk.type='password';
  document.getElementById('tgChat').value=settings.tg.chat;
  renderTg();tgDlg.showModal();
});
document.getElementById('tgEye').addEventListener('click',()=>eye('tgToken'));
document.getElementById('tgCancel').addEventListener('click',()=>closeDlg(tgDlg));
document.getElementById('tgForm').addEventListener('submit',async e=>{
  e.preventDefault();
  const tk=document.getElementById('tgToken'), ch=document.getElementById('tgChat');
  const token=tk.value.trim(), chat=ch.value.trim()||'0';
  if(!token&&!settings.tg.token){toast(t('tgNeedToken'),true);tk.focus();return}
  if(token&&!/^\d{5,}:[\w-]{20,}$/.test(token)){toast(t('tgBadToken'),true);tk.focus();return}
  if(!/^-?\d+$/.test(chat)){toast(t('tgBadChat'),true);ch.focus();return}
  if(await saveSettings({tgToken:token,tgChat:chat})){if(lastData)lastData.tgSt=1;closeDlg(tgDlg);renderSettings()}
});
document.getElementById('tgOff').addEventListener('click',async()=>{
  if(!confirm(t('tgOffQ')))return;
  if(await saveSettings({tgOff:'1'},t('tgSavedOff'))){if(lastData)lastData.tgSt=0;closeDlg(tgDlg);renderSettings()}
});

// Точка доступа: новый пароль (8–63 символа); после сохранения плата перезапустит точку
document.getElementById('rowAp').addEventListener('click',()=>{
  if(!settings)return;
  document.getElementById('apSsid').textContent=t('apSsid').replace('%s',settings.ap);
  document.getElementById('apWarn').textContent=t('apWarn').replace('%s',settings.ap);
  const p=document.getElementById('apPass');p.value='';p.type='password';
  apDlg.showModal();
});
document.getElementById('apEye').addEventListener('click',()=>eye('apPass'));
document.getElementById('apCancel').addEventListener('click',()=>closeDlg(apDlg));
document.getElementById('apForm').addEventListener('submit',async e=>{
  e.preventDefault();
  const pass=document.getElementById('apPass').value;
  if(pass.length<8||pass.length>63){toast(t('apBad'),true);document.getElementById('apPass').focus();return}
  if(await saveSettings({apPass:pass},t('apSaved').replace('%s',settings.ap)))closeDlg(apDlg);
});

// Короткое сообщение внизу экрана (2.2 с)
function toast(msg,err){
  const el=document.getElementById('toast');
  el.textContent=msg;el.className='toast show'+(err?' err':'');
  clearTimeout(el._t);el._t=setTimeout(()=>{el.className='toast'+(err?' err':'')},2200);
}

// Цветовые шкалы: [последнее «зелёное» значение, последнее «жёлтое»], выше — красный
//  CO2: до 1099 / до 1800 ppm
//  PM10: 0–54 / 55–154 / 155+ (US EPA AQI);  PM2.5: 0–9 / 10–35 / 36+ (US EPA AQI, 2024)
//  PM1.0: 0–10 / 11–20 / 21+ (официальной шкалы нет)
const SCALES={co2:[1099,1800],pm1:[10,20],pm25:[9,35],pm10:[54,154]};
function level(key,v){
  const s=SCALES[key];
  if(!s||v===null||v===undefined)return '';
  return v<=s[0]?'ok':v<=s[1]?'warn':'danger';
}

// Подсказки «i» на карточках со шкалой. Диапазоны берутся из SCALES — менять границы только там.
const INFO={ru:{
  co2:{title:'CO₂ — углекислый газ',unit:'ppm',text:'Показывает, насколько «надышано» в помещении.',
       lv:['норма, воздух свежий','душно — пора проветрить','очень душно, падает концентрация — проветрите']},
  pm1:{title:'PM1.0 — частицы до 1 мкм',unit:'мкг/м³',text:'Сверхмелкие частицы: дым, сажа, выхлоп.',
       lv:['низкий уровень','повышенный','высокий'],note:'Официальной шкалы для PM1.0 нет.'},
  pm25:{title:'PM2.5 — частицы до 2,5 мкм',unit:'мкг/м³',text:'Дым, смог, выхлоп. Проникают глубоко в лёгкие.',
       lv:['хорошо','умеренно — чувствительным людям лучше ограничить нагрузку','вредно для здоровья'],
       note:'Шкала US EPA (2024), рассчитана на среднее за 24 часа.'},
  pm10:{title:'PM10 — частицы до 10 мкм',unit:'мкг/м³',text:'Пыль, пыльца, споры плесени.',
       lv:['хорошо','умеренно','вредно для здоровья'],note:'Шкала US EPA, рассчитана на среднее за 24 часа.'}
},en:{
  co2:{title:'CO₂ — carbon dioxide',unit:'ppm',text:'Shows how stuffy the room air is.',
       lv:['normal, fresh air','stuffy — time to ventilate','very stuffy, focus drops — ventilate now']},
  pm1:{title:'PM1.0 — particles up to 1 µm',unit:'µg/m³',text:'Ultrafine particles: smoke, soot, exhaust.',
       lv:['low','elevated','high'],note:'There is no official scale for PM1.0.'},
  pm25:{title:'PM2.5 — particles up to 2.5 µm',unit:'µg/m³',text:'Smoke, smog, exhaust. Penetrate deep into the lungs.',
       lv:['good','moderate — sensitive people should limit exertion','unhealthy'],
       note:'US EPA scale (2024), defined for 24-hour averages.'},
  pm10:{title:'PM10 — particles up to 10 µm',unit:'µg/m³',text:'Dust, pollen, mold spores.',
       lv:['good','moderate','unhealthy'],note:'US EPA scale, defined for 24-hour averages.'}
}};

const tip=document.createElement('div');
tip.id='infotip';tip.setAttribute('role','tooltip');
document.body.appendChild(tip);
let tipBtn=null;

function infoHTML(key){
  const s=SCALES[key], f=INFO[lang()][key];
  const rng=[t('upTo')+' '+s[0],(s[0]+1)+'–'+s[1],t('from')+' '+(s[1]+1)], cls=['ok','warn','danger'];
  return `<b>${f.title}</b>${f.text}`+
    cls.map((c,i)=>`<div class="row"><span class="sw" style="background:rgb(var(--${c}))"></span>`+
      `<span><span class="rng">${rng[i]} ${f.unit}</span> — ${f.lv[i]}</span></div>`).join('')+
    (f.note?`<div class="note">${f.note}</div>`:'');
}
function showTip(btn){
  tipBtn=btn;
  tip.innerHTML=infoHTML(btn.dataset.key);
  tip.classList.add('on');
  // под значком, правым краем к значку; если не влезает снизу — над ним
  const r=btn.getBoundingClientRect(), w=tip.offsetWidth, h=tip.offsetHeight;
  let left=Math.max(8,Math.min(innerWidth-w-8,r.right-w));
  let top=r.bottom+8;
  if(top+h>innerHeight-8)top=Math.max(8,r.top-h-8);
  tip.style.left=left+'px';tip.style.top=top+'px';
}
function hideTip(){tip.classList.remove('on');tipBtn=null}

for(const key in INFO.ru){
  const b=document.createElement('button');
  b.type='button';b.className='info';b.textContent='i';b.dataset.key=key;
  b.setAttribute('aria-label',t('howTo')+': '+INFO[lang()][key].title);
  b.addEventListener('pointerenter',e=>{if(e.pointerType==='mouse')showTip(b)});
  b.addEventListener('pointerleave',e=>{if(e.pointerType==='mouse')hideTip()});
  b.addEventListener('focus',()=>{if(b.matches(':focus-visible'))showTip(b)});  // только с клавиатуры
  b.addEventListener('blur',hideTip);
  b.addEventListener('click',e=>{e.stopPropagation();tipBtn===b&&e.pointerType!=='mouse'?hideTip():showTip(b)});
  document.getElementById(key).closest('.card').appendChild(b);
}
document.addEventListener('click',hideTip);
document.addEventListener('keydown',e=>{if(e.key==='Escape')hideTip()});
addEventListener('scroll',hideTip,{passive:true});

// Графики истории: отдельный график на каждый показатель (у каждого своя шкала)
// label / unit — либо готовый текст, либо ключ перевода (lk / uk)
const CHARTS=[
  {key:'co2',label:'CO₂',unit:'ppm',d:0},
  {key:'pm1',label:'PM1.0',uk:'ugm3',d:0},
  {key:'pm25',label:'PM2.5',uk:'ugm3',d:0},
  {key:'pm10',label:'PM10',uk:'ugm3',d:0},
  {key:'temperature',lk:'temp',unit:'°C',d:1},
  {key:'humidity',lk:'hum',unit:'%',d:0},
  {key:'pressure',lk:'press',uk:'mmhg',d:0}];
const W=320,H=140,PL=40,PR=10,PT=10,PB=22, NS='http://www.w3.org/2000/svg';
let hist={time:[]};
const cLabel=c=>c.lk?t(c.lk):c.label, cUnit=c=>c.uk?t(c.uk):c.unit;

const box=document.getElementById('charts');
CHARTS.forEach(c=>{
  c.el=document.createElement('div');
  c.el.className='chart';
  c.el.innerHTML=`<div class="lbl"></div><svg viewBox="0 0 ${W} ${H}" role="img"></svg><div class="tip"></div>`;
  box.appendChild(c.el);
  c.svg=c.el.querySelector('svg');
  c.tip=c.el.querySelector('.tip');
  chartHeader(c);
  c.svg.addEventListener('pointermove',e=>hover(c,e));
  c.svg.addEventListener('pointerleave',()=>hover(c,null));
});
function chartHeader(c){
  c.el.querySelector('.lbl').innerHTML=`<b>${cLabel(c)}</b>, ${cUnit(c)}`;
  c.svg.setAttribute('aria-label',cLabel(c)+': '+t('historyAria'));
}

function el(tag,attrs,parent){
  const n=document.createElementNS(NS,tag);
  for(const k in attrs)n.setAttribute(k,attrs[k]);
  parent.appendChild(n);return n;
}

function drawChart(c){
  const svg=c.svg, vals=hist[c.key]||[], n=vals.length;
  svg.innerHTML='';
  const nums=vals.filter(v=>v!==null);
  // пороги шкалы — посередине между последним значением уровня и первым значением следующего
  const sc=SCALES[c.key], thr=sc?[[sc[0]+.5,'w'],[sc[1]+.5,'d']]:[];
  if(!nums.length){el('text',{x:W/2,y:H/2,'text-anchor':'middle',class:'empty'},svg).textContent=t('noData');c.pts=null;return;}

  // шкала Y: диапазон данных с запасом 10%; пороги CO2 расширяют шкалу, только если близко
  let lo=Math.min(...nums), hi=Math.max(...nums);
  thr.forEach(([t])=>{if(t<=hi*1.15&&t>=lo)hi=Math.max(hi,t)});
  if(hi===lo){hi+=1;lo-=1}
  const pad=(hi-lo)*.1; lo-=pad; hi+=pad;
  const x=i=>n<2?(PL+W-PR)/2:PL+i*(W-PL-PR)/(n-1);
  const y=v=>PT+(hi-v)*(H-PT-PB)/(hi-lo);

  // сетка и подписи оси Y: круглый шаг (1, 2, 5 × 10ⁿ), около 3 линий
  const raw=(hi-lo)/3, mag=Math.pow(10,Math.floor(Math.log10(raw))), f=raw/mag;
  const step=(f<1.5?1:f<3.5?2:f<7.5?5:10)*mag, dec=Math.max(0,-Math.floor(Math.log10(step)));
  for(let v=Math.ceil(lo/step)*step;v<=hi;v+=step){
    const yy=y(v);
    el('line',{x1:PL,x2:W-PR,y1:yy,y2:yy,class:'gl'},svg);
    el('text',{x:PL-6,y:yy+3,'text-anchor':'end',class:'ax'},svg).textContent=v.toFixed(dec);
  }
  // пороги
  thr.forEach(([t,cls])=>{
    if(t>lo&&t<hi)el('line',{x1:PL,x2:W-PR,y1:y(t),y2:y(t),class:'thr '+cls},svg);
  });
  // подписи оси X: первая и последняя точка
  const tm=hist.time||[];
  el('text',{x:x(0),y:H-6,'text-anchor':n<2?'middle':'start',class:'ax'},svg).textContent=tm[0]||'';
  if(n>1)el('text',{x:x(n-1),y:H-6,'text-anchor':'end',class:'ax'},svg).textContent=tm[n-1]||'';

  // сглаженная линия (разрывается там, где нет данных)
  let d='',seg=[];
  vals.forEach((v,i)=>{
    if(v!==null)seg.push([x(i),y(v)]);
    if((v===null||i===n-1)&&seg.length){d+=smoothPath(seg);seg=[]}
  });
  const line=el('path',{d,class:'ln'},svg);

  // Показатели со шкалой: цвет линии по шкале. Вертикальный градиент с резкими переходами на порогах —
  // отрезок, пересекающий порог, меняет цвет ровно в точке пересечения.
  if(sc){
    const g=el('linearGradient',{id:'lvl-'+c.key,gradientUnits:'userSpaceOnUse',x1:0,y1:0,x2:0,y2:H},el('defs',{},svg));
    const at=v=>Math.max(0,Math.min(1,y(v)/H));
    const tw=thr[0][0], td=thr[1][0];
    [[0,'danger'],[at(td),'danger'],[at(td),'warn'],[at(tw),'warn'],[at(tw),'ok'],[1,'ok']]
      .forEach(([o,cls])=>el('stop',{offset:o,class:'s-'+cls},g));
    line.setAttribute('stroke','url(#lvl-'+c.key+')');
    line.style.stroke='url(#lvl-'+c.key+')';
  }
  // точка на последнем значении
  for(let i=n-1;i>=0;i--)if(vals[i]!==null){el('circle',{cx:x(i),cy:y(vals[i]),r:4,class:'dot '+lvl(c,vals[i])},svg);break}

  // слой наведения: перекрестие + точка
  c.cross=el('line',{y1:PT,y2:H-PB,class:'cross',visibility:'hidden'},svg);
  c.hdot=el('circle',{r:4,class:'dot',visibility:'hidden'},svg);
  c.pts={n,x,y,vals,tm};
}

// Сглаживание: монотонная кубическая интерполяция (Fritsch–Carlson). Кривая проходит через все точки
// и не выходит за пределы соседних значений — без ложных пиков и пересечений порогов.
function smoothPath(p){
  const f=v=>v.toFixed(1), n=p.length;
  if(n===1)return `M${f(p[0][0])} ${f(p[0][1])}h0.1`;  // одиночная точка — короткий штрих
  if(n===2)return `M${f(p[0][0])} ${f(p[0][1])}L${f(p[1][0])} ${f(p[1][1])}`;
  const dx=[],s=[],m=[];
  for(let i=0;i<n-1;i++){dx[i]=p[i+1][0]-p[i][0];s[i]=(p[i+1][1]-p[i][1])/dx[i]}
  m[0]=s[0];m[n-1]=s[n-2];
  for(let i=1;i<n-1;i++)m[i]=s[i-1]*s[i]<=0?0:(s[i-1]+s[i])/2;
  for(let i=0;i<n-1;i++){  // ограничение наклонов, чтобы не было выбросов
    if(s[i]===0){m[i]=m[i+1]=0;continue}
    const a=m[i]/s[i],b=m[i+1]/s[i],h=a*a+b*b;
    if(h>9){const t=3/Math.sqrt(h);m[i]=t*a*s[i];m[i+1]=t*b*s[i]}
  }
  let d=`M${f(p[0][0])} ${f(p[0][1])}`;
  for(let i=0;i<n-1;i++){
    const h=dx[i]/3;
    d+=`C${f(p[i][0]+h)} ${f(p[i][1]+m[i]*h)} ${f(p[i+1][0]-h)} ${f(p[i+1][1]-m[i+1]*h)} ${f(p[i+1][0])} ${f(p[i+1][1])}`;
  }
  return d;
}

// Уровень точки по шкале показателя (как у карточки); без шкалы — ''
function lvl(c,v){return level(c.key,v)}

function hover(c,e){
  const p=c.pts;
  if(!e||!p){c.tip.classList.remove('on');if(c.cross){c.cross.setAttribute('visibility','hidden');c.hdot.setAttribute('visibility','hidden')}return}
  const r=c.svg.getBoundingClientRect(), sx=(e.clientX-r.left)*W/r.width;
  const i=p.n<2?0:Math.max(0,Math.min(p.n-1,Math.round((sx-PL)/(W-PL-PR)*(p.n-1))));
  const v=p.vals[i], xx=p.x(i);
  c.cross.setAttribute('x1',xx);c.cross.setAttribute('x2',xx);c.cross.setAttribute('visibility','visible');
  if(v!==null){c.hdot.setAttribute('cx',xx);c.hdot.setAttribute('cy',p.y(v));c.hdot.setAttribute('class','dot '+lvl(c,v));c.hdot.setAttribute('visibility','visible')}
  else c.hdot.setAttribute('visibility','hidden');
  c.tip.textContent=(p.tm[i]||'')+' · '+(v===null?t('noDataLow'):Number(v).toFixed(c.d)+' '+cUnit(c));
  // позиция подсказки над точкой, в пределах карточки
  const cr=c.el.getBoundingClientRect(), scale=r.width/W;
  const top=r.top-cr.top+(v===null?PT:p.y(v))*scale-8;
  let left=r.left-cr.left+xx*scale;
  const half=c.tip.offsetWidth/2, maxL=c.el.clientWidth-half-4;
  left=Math.max(half+4,Math.min(maxL,left));
  c.tip.style.left=left+'px';c.tip.style.top=top+'px';
  c.tip.classList.add('on');
}

applyLang();
update();
setInterval(update,15000);
</script></body></html>)HTML";
