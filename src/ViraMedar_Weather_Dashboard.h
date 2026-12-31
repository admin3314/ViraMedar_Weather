#pragma once
// طراحی و برنامه‌نویسی: سید مصطفی میر موسوی | ViraMedar | @viramedar
#include <Arduino.h>

static const char WEATHER_DASHBOARD_HTML[] PROGMEM = R"VIRAHTML(
<!doctype html>
<html lang="fa" dir="rtl">
<head>
<meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>ViraMedar Weather</title>
<style>
:root{color-scheme:dark;--bg:#101820;--panel:#192631;--line:#304453;--txt:#edf5fa;--muted:#a9bac6;--accent:#24b8d5;--ok:#47c58a;--bad:#ff7777}
*{box-sizing:border-box}body{margin:0;background:var(--bg);color:var(--txt);font-family:Tahoma,Arial,sans-serif;line-height:1.8}
main{max-width:820px;margin:auto;padding:18px}.head{padding:18px 4px 8px}.head
{   padding:18px 4px 8px;
    display:flex;
    align-items:center;
    gap:24px;
    direction:rtl;
    text-align:right;
}

.brand-logo{
    display:block;
    width:155px;
    max-width:none;
    height:auto;
    margin:0;
    order:2;
    flex-shrink:0;
}

.head-info {
    flex: 1;
    min-width: 0;
    text-align: right;
    display: block;
}

.head-info h1 {
    display: block;
    white-space: nowrap;
    margin: 0 0 12px;
}

.head-info p,
.head-info .status {
    display: inline;
    margin: 0;
    white-space: nowrap;
}

.location-actions {
  display: flex;
  flex-direction: row;
  gap: 10px;
  flex-wrap: wrap;
  align-items: center;
}

.head h1,
.head p,
.head .status{
    text-align:right;
}.head p{color:var(--muted);margin:2px 0 12px}
.card{background:var(--panel);border:1px solid var(--line);border-radius:14px;padding:17px;margin:13px 0}.card h2{font-size:17px;margin:0 0 12px;color:#8fe5f4}
label{display:block;font-size:13px;color:var(--muted);margin:8px 0 4px}input,select{width:auto;display:block;box-sizing:border-box;background:#0e1921;color:var(--txt);border:1px solid var(--line);border-radius:8px;padding:11px;font:inherit;min-width:0}
button{border:0;border-radius:8px;background:var(--accent);color:#06202a;padding:10px 16px;font:inherit;font-weight:bold;cursor:pointer;margin-top:10px}button.secondary{background:#344a59;color:var(--txt)}button.danger{background:#b8323e;color:#fff}button:disabled{opacity:.5}
.row{display:flex;gap:9px;align-items:end}.row>*{flex:1}.status{font-size:13px;color:var(--muted);margin-top:8px}.good{color:var(--ok)}.error{color:var(--bad)}
.results{margin-top:10px;display:grid;gap:7px}.city{width:auto;display:block;text-align:right;background:#10202a;color:var(--txt);border:1px solid var(--line);padding:10px;border-radius:8px}.city small{display:block;color:var(--muted);font-weight:normal}
.grid{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:10px}.page{border:1px solid var(--line);border-radius:9px;padding:10px}.page .check{display:flex;align-items:center;gap:8px;color:var(--txt)}.page .check input{width:auto}
@media(max-width:540px){main{padding:10px}.row{display:block}.grid{grid-template-columns:1fr}.head h1{font-size:20px}}
#footer {
    position: relative;
    width: auto;
    max-width: none;
    box-sizing: border-box;
    margin: 25px 0 15px;
    text-align: center;
    font-size: 12px;
    color: #aaa;
    background: rgba(15,15,15,0.6);
    border: 1px solid rgba(255,255,255,0.08);
    backdrop-filter: blur(12px);
    -webkit-backdrop-filter: blur(12px);
    border-radius: 14px;
    padding: 8px;
    box-shadow: 0 10px 30px rgba(0,0,0,0.6);
}

#footer a {
    text-decoration: none;
}

#footer a:hover {
    color: #fff !important;
}

.weather-hero{display:grid;grid-template-columns:1fr 1fr;gap:12px;align-items:stretch}
.weather-main{background:#10232e;border:1px solid var(--line);border-radius:12px;padding:14px;display:flex;align-items:center;gap:14px;min-width:0}
.weather-icon{font-size:48px;line-height:1}
.weather-temp{font-size:34px;font-weight:bold;direction:ltr;text-align:right;line-height:1.3}
.weather-city{color:var(--muted);font-size:12px}
.weather-metrics{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:8px}
.weather-metric{background:#10232e;border:1px solid var(--line);border-radius:10px;padding:10px;min-width:0}
.weather-metric small{display:block;color:var(--muted);font-size:11px}
.weather-metric strong{font-size:18px;direction:ltr;display:block}
.weather-list{display:grid;gap:7px}
.weather-row{display:flex;justify-content:space-between;align-items:center;gap:8px;background:#10232e;border-radius:8px;padding:8px 10px;font-size:13px}
.weather-row .muted{color:var(--muted)}
.weather-chart{display:flex;align-items:end;gap:6px;height:95px;padding:8px 2px 0}
.weather-chart-item{flex:1;min-width:0;display:flex;flex-direction:column;align-items:center;justify-content:end;gap:4px;height:95px;font-size:10px;color:var(--muted)}
.weather-chart-bar{width:24px;min-height:4px;background:linear-gradient(180deg,#24b8d5,#2874a5);border-radius:5px 5px 2px 2px}
.weather-state{font-size:12px;color:var(--muted);margin-top:8px}
@media(max-width:540px){.weather-hero{grid-template-columns:1fr}.weather-temp{font-size:30px}}
</style>%VIRA_CUSTOM_HEAD%
</head>
<body><main>
<div class="head"><img class="brand-logo" src="data:image/webp;base64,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" alt="ViraMedar"><div class="head-info"><h1>ویرا‌مدار | نمایشگر هوشمند آب‌وهوا</h1><p>مدیریت نمایشگر هوشمند آب‌وهوا</p><div id="deviceStatus" class="status">در حال دریافت وضعیت دستگاه...</div></div></div>

<section class="card" id="weatherCard">
  <div style="display:flex;justify-content:space-between;align-items:center;gap:10px;flex-wrap:wrap">
    <h2 style="margin:0">وضعیت آب‌وهوا</h2>
    <button type="button" class="secondary" style="margin:0" onclick="loadWeather()">به‌روزرسانی نمایش</button>
  </div>
  <div id="weatherState" class="weather-state">در حال دریافت اطلاعات از دستگاه...</div>
  <div class="weather-hero" style="margin-top:12px">
    <div class="weather-main">
      <div id="currentIcon" class="weather-icon">🌤️</div>
      <div style="min-width:0">
        <div id="currentTemp" class="weather-temp">--°</div>
        <div id="currentCity" class="weather-city">--</div>
        <div id="currentAge" class="weather-state">هنوز اطلاعاتی دریافت نشده</div>
      </div>
    </div>
    <div class="weather-metrics">
      <div class="weather-metric"><small>رطوبت بیرون</small><strong id="outHumidity">--&#37;</strong></div>
      <div class="weather-metric"><small>دمای داخل</small><strong id="inTemperature">--°C</strong></div>
      <div class="weather-metric"><small>رطوبت داخل</small><strong id="inHumidity">--&#37;</strong></div>
      <div class="weather-metric"><small>وضعیت ارتباط</small><strong id="weatherConnection">--</strong></div>
    </div>
  </div>
  <h3 style="font-size:14px;margin:18px 0 8px">پیش‌بینی سه‌روزه</h3>
  <div id="forecastList" class="weather-list"><div class="weather-row">اطلاعاتی در دسترس نیست</div></div>
  <h3 style="font-size:14px;margin:18px 0 8px">نمودار دمای ۲۴ ساعت آینده</h3>
  <div id="weatherChart" class="weather-chart"></div>
  <div id="weatherUpdated" class="weather-state">زمان دریافت: --</div>
</section>

<section class="card"><h2>تنظیم کلید OpenWeatherMap</h2>
<div id="keyState" class="status">وضعیت کلید بررسی می‌شود...</div>
<label for="apiKey">کلید API جدید</label><input id="apiKey" type="password" autocomplete="off" placeholder="برای حفظ کلید فعلی خالی بگذارید">
<div class="row"><button type="button" onclick="toggleKey()" class="secondary">نمایش / مخفی</button><button type="button" onclick="saveKey()">ذخیره کلید</button></div><div id="keyMsg" class="status"></div>
</section>
<section class="card"><h2>انتخاب شهر</h2>
<label for="citySelect">شهر موردنظر را از فهرست انتخاب کنید</label>
<select id="citySelect"><option value="">در حال بارگذاری فهرست شهرها...</option></select>
<div class="status">فهرست شهرها داخل برنامه ذخیره شده است؛ مختصات هر شهر به‌صورت خودکار انتخاب می‌شود و برای یافتن شهر نیازی به اینترنت نیست.</div>
<button type="button" onclick="saveSelectedCity()">انتخاب و ذخیره شهر</button>
<div id="cityMsg" class="status"></div>
<hr style="border:0;border-top:1px solid var(--line);margin:18px 0">
<h2 style="font-size:15px">افزودن موقعیت دلخواه</h2>
<div class="status">اگر شهر یا نقطه موردنظر در فهرست نیست، نام و مختصات آن را وارد کنید.</div>
<label for="manualCityName">نام شهر یا موقعیت</label><input id="manualCityName" type="text" maxlength="39" placeholder="مثلاً: Lahijan یا نام دلخواه">
<div class="row">
  <div><label for="manualCityLon">طول جغرافیایی (Longitude)</label><input id="manualCityLon" type="number" step="any" min="-180" max="180" placeholder="مثلاً 50.0039"></div>
  <div><label for="manualCityLat">عرض جغرافیایی (Latitude)</label><input id="manualCityLat" type="number" step="any" min="-90" max="90" placeholder="مثلاً 37.2072"></div>
</div>
<div class="location-actions">
<button type="button" onclick="saveManualCity()">ذخیره موقعیت دستی</button>
<button type="button" onclick="window.open('https://weather-maps.openweathermap.org/','_blank')">پیداکردن مکان روی نقشه</button>
</div>
<div id="manualCityMsg" class="status"></div>
</section>
<section class="card"><h2>مدیریت صفحات OLED</h2><div class="status">صفحات غیرفعال در چرخه نمایش شرکت نمی‌کنند. ترتیب با شماره جایگاه مشخص می‌شود.</div>
<div id="pages" class="grid"></div><label for="startPage">صفحه شروع</label><select id="startPage"><option value="0">تاریخ و ساعت</option><option value="1">آب‌وهوای فعلی</option><option value="2">پیش‌بینی سه‌روزه</option><option value="3">نمودار ۲۴ ساعته</option></select>
<div class="grid" id="orderFields"></div><button type="button" onclick="savePages()">ذخیره تنظیمات صفحات</button>
<div id="pageMsg" class="status"></div>
</section>
<section class="card"><h2>بازنشانی کامل دستگاه</h2>
<div class="status">با این کار کلید API، شهر و موقعیت ذخیره‌شده، تنظیمات صفحات و اطلاعات اتصال Wi‑Fi پاک می‌شوند. دستگاه راه‌اندازی مجدد شده و برای اتصال Wi‑Fi وارد حالت راه‌اندازی می‌شود.</div>
<button type="button" class="danger" onclick="restoreDefaults()">RestoreDefault</button>
<div id="restoreMsg" class="status"></div>
</section>

%VIRA_CUSTOM_BODY%
<div id="footer">

    <hr style="border:0;border-top:1px solid #444;margin:10px;">

    <div style="text-align:center;font-size:13px;color:#888;">

        Powered By
        <span style="color:#fff">@viramedar</span>

        <br>

        🔗

        <a href="https://youtube.com/@viramedar"
           target="_blank" style="color:#ff5555;">YouTube</a> |

        <a href="https://t.me/viramedar"
           target="_blank" style="color:#55aaff;">Telegram</a> |

        <a href="https://instagram.com/viramedar"
           target="_blank" style="color:#ff55ff;">Instagram</a> |

        <a href="https://github.com/admin3314"
           target="_blank" style="color:#fff;">GitHub</a>

    </div>

    <br>

    <div style="font-size:11px;direction:ltr;color:#777;">
        © 2026 ViraMedar. All Rights Reserved.
    </div>

</div>

</main>
<script>
const pageNames=['تاریخ و ساعت','آب‌وهوای فعلی','پیش‌بینی سه‌روزه','نمودار ۲۴ ساعته'];
const cityList=[
{name:'Arak',fa:'اراک',province:'مرکزی',lat:34.0917,lon:49.6892},
{name:'Ardabil',fa:'اردبیل',province:'اردبیل',lat:38.2498,lon:48.2933},
{name:'Bandar Abbas',fa:'بندرعباس',province:'هرمزگان',lat:27.1865,lon:56.2808},
{name:'Bandar Bushehr',fa:'بوشهر',province:'بوشهر',lat:28.9234,lon:50.8203},
{name:'Birjand',fa:'بیرجند',province:'خراسان جنوبی',lat:32.8663,lon:59.2211},
{name:'Bojnord',fa:'بجنورد',province:'خراسان شمالی',lat:37.4747,lon:57.3290},
{name:'Gorgan',fa:'گرگان',province:'گلستان',lat:36.8456,lon:54.4393},
{name:'Hamadan',fa:'همدان',province:'همدان',lat:34.7992,lon:48.5146},
{name:'Ilam',fa:'ایلام',province:'ایلام',lat:33.6374,lon:46.4227},
{name:'Isfahan',fa:'اصفهان',province:'اصفهان',lat:32.6546,lon:51.6680},
{name:'Karaj',fa:'کرج',province:'البرز',lat:35.8400,lon:50.9391},
{name:'Kerman',fa:'کرمان',province:'کرمان',lat:30.2839,lon:57.0834},
{name:'Kermanshah',fa:'کرمانشاه',province:'کرمانشاه',lat:34.3142,lon:47.0650},
{name:'Khorramabad',fa:'خرم‌آباد',province:'لرستان',lat:33.4878,lon:48.3558},
{name:'Mashhad',fa:'مشهد',province:'خراسان رضوی',lat:36.2972,lon:59.6067},
{name:'Qazvin',fa:'قزوین',province:'قزوین',lat:36.2688,lon:50.0041},
{name:'Qom',fa:'قم',province:'قم',lat:34.6416,lon:50.8746},
{name:'Rasht',fa:'رشت',province:'گیلان',lat:37.2808,lon:49.5832},
{name:'Sanandaj',fa:'سنندج',province:'کردستان',lat:35.3149,lon:46.9988},
{name:'Semnan',fa:'سمنان',province:'سمنان',lat:35.5769,lon:53.3921},
{name:'Sari',fa:'ساری',province:'مازندران',lat:36.5633,lon:53.0601},
{name:'Shahr-e Kord',fa:'شهرکرد',province:'چهارمحال و بختیاری',lat:32.3256,lon:50.8644},
{name:'Shiraz',fa:'شیراز',province:'فارس',lat:29.5918,lon:52.5837},
{name:'Tabriz',fa:'تبریز',province:'آذربایجان شرقی',lat:38.0962,lon:46.2738},
{name:'Tehran',fa:'تهران',province:'تهران',lat:35.6892,lon:51.3890},
{name:'Urmia',fa:'ارومیه',province:'آذربایجان غربی',lat:37.5527,lon:45.0761},
{name:'Yasuj',fa:'یاسوج',province:'کهگیلویه و بویراحمد',lat:30.6682,lon:51.5879},
{name:'Yazd',fa:'یزد',province:'یزد',lat:31.8974,lon:54.3569},
{name:'Zahedan',fa:'زاهدان',province:'سیستان و بلوچستان',lat:29.4963,lon:60.8629},
{name:'Zanjan',fa:'زنجان',province:'زنجان',lat:36.6736,lon:48.4787},
{name:'Abadan',fa:'آبادان',province:'خوزستان',lat:30.3392,lon:48.3043},
{name:'Ahvaz',fa:'اهواز',province:'خوزستان',lat:31.3183,lon:48.6706},
{name:'Amol',fa:'آمل',province:'مازندران',lat:36.4696,lon:52.3507},
{name:'Babol',fa:'بابل',province:'مازندران',lat:36.5513,lon:52.6789},
{name:'Kashan',fa:'کاشان',province:'اصفهان',lat:33.9850,lon:51.4100},
{name:'Kish',fa:'کیش',province:'هرمزگان',lat:26.5570,lon:54.0194},
{name:'Maragheh',fa:'مراغه',province:'آذربایجان شرقی',lat:37.3892,lon:46.2374},
{name:'Neyshabur',fa:'نیشابور',province:'خراسان رضوی',lat:36.2133,lon:58.7958},
{name:'Qeshm',fa:'قشم',province:'هرمزگان',lat:26.9581,lon:56.2719},
{name:'Sabzevar',fa:'سبزوار',province:'خراسان رضوی',lat:36.2126,lon:57.6819}
];
const $=id=>document.getElementById(id);
let currentCountry='IR';
let apiKeyExists=false;
function renderCityList(){const select=$('citySelect');select.innerHTML='<option value="">یک شهر را انتخاب کنید...</option>';cityList.forEach((c,i)=>{const o=document.createElement('option');o.value=String(i);o.textContent=c.fa+' — '+c.name+' ('+c.province+')';select.appendChild(o)})}
async function api(url,options){const r=await fetch(url,options||{});const d=await r.json();if(!r.ok)throw new Error(d.error||'خطا در ارتباط با دستگاه');return d}
function toggleKey(){$('apiKey').type=$('apiKey').type==='password'?'text':'password'}

function weatherIcon(code){const c=String(code||'').slice(0,2);return ({'01':'☀️','02':'🌤️','03':'☁️','04':'☁️','09':'🌧️','10':'🌦️','11':'⛈️','13':'❄️','50':'🌫️'})[c]||'🌡️'}
function ageText(seconds,stale){if(seconds===undefined||seconds===null)return 'زمان دریافت نامشخص';let s=Number(seconds)||0;let value=s<60?'کمتر از یک دقیقه':s<3600?Math.floor(s/60)+' دقیقه قبل':Math.floor(s/3600)+' ساعت قبل';return (stale?'قدیمی · ':'آخرین دریافت · ')+value}
function weatherTime(epoch){if(!epoch)return '--';return new Intl.DateTimeFormat('fa-IR',{weekday:'short',hour:'2-digit',minute:'2-digit'}).format(new Date(Number(epoch)*1000))}
async function loadWeather(){try{const d=await api('/api/weather');const c=d.current||{},i=d.indoor||{},f=d.forecast||{},ch=d.chart||{};
$('weatherState').textContent=d.wifi?'اطلاعات از حافظه دستگاه خوانده می‌شود.':'ارتباط Wi-Fi قطع است؛ آخرین اطلاعات ذخیره‌شده نمایش داده می‌شود.';
$('weatherConnection').textContent=d.wifi?'متصل':'قطع';$('weatherConnection').style.color=d.wifi?'var(--ok)':'var(--bad)';
$('currentTemp').textContent=c.valid?Number(c.temperature).toFixed(1)+'°C':'--°';$('currentIcon').textContent=c.valid?weatherIcon(c.icon):'🌡️';$('currentCity').textContent=esc(d.city||'');$('outHumidity').textContent=c.valid?Number(c.humidity)+String.fromCharCode(37):'--'+String.fromCharCode(37);$('currentAge').textContent=c.valid?ageText(c.ageSeconds,c.stale):'هنوز اطلاعات آب‌وهوا دریافت نشده';
$('inTemperature').textContent=i.valid?Number(i.temperature).toFixed(1)+'°C':'--°C';$('inHumidity').textContent=i.valid?Number(i.humidity).toFixed(0)+String.fromCharCode(37):'--'+String.fromCharCode(37);
const fl=$('forecastList');fl.innerHTML='';if(f.valid&&Array.isArray(f.items)&&f.items.length){f.items.forEach(x=>{const row=document.createElement('div');row.className='weather-row';row.innerHTML='<span>'+esc(weatherTime(x.time))+'</span><span>'+weatherIcon(x.icon)+' <b>'+Number(x.temperature).toFixed(1)+'°C</b></span>';fl.appendChild(row)})}else fl.innerHTML='<div class="weather-row">پیش‌بینی هنوز دریافت نشده است.</div>';
const chart=$('weatherChart');chart.innerHTML='';if(ch.valid&&Array.isArray(ch.items)&&ch.items.length){const vals=ch.items.map(x=>Number(x.temperature));const min=Math.min(...vals),max=Math.max(...vals),range=Math.max(1,max-min);ch.items.forEach(x=>{const wrap=document.createElement('div');wrap.className='weather-chart-item';const val=Number(x.temperature);const bar=document.createElement('div');bar.className='weather-chart-bar';bar.style.height=(18+((val-min)/range)*58)+'px';const temp=document.createElement('span');temp.textContent=val.toFixed(0)+'°';const tm=document.createElement('span');tm.textContent=new Intl.DateTimeFormat('fa-IR',{hour:'2-digit'}).format(new Date(Number(x.time)*1000));wrap.append(bar,temp,tm);chart.appendChild(wrap)})}else chart.innerHTML='<span class="weather-state">نمودار هنوز دریافت نشده است.</span>';
$('weatherUpdated').textContent='آب‌وهوا: '+(c.valid?ageText(c.ageSeconds,c.stale):'بدون داده')+' | سنسور داخل: '+(i.valid?ageText(i.ageSeconds,i.stale):'بدون داده')+' | پیش‌بینی: '+(f.valid?ageText(f.ageSeconds,f.stale):'بدون داده');
}catch(e){$('weatherState').textContent='دریافت اطلاعات آب‌وهوا از دستگاه ناموفق بود: '+e.message}}

async function loadStatus(){try{const d=await api('/api/status');currentCountry=d.country||'IR';$('deviceStatus').innerHTML='شبکه: <b class="'+(d.wifi?'good':'error')+'">'+(d.wifi?'متصل':'قطع')+'</b> | شهر انتخاب‌شده: <b>'+esc(d.city+'، '+d.country)+'</b>';
apiKeyExists=!!d.hasApiKey;
$('keyState').textContent=apiKeyExists
  ?'✓ کلید API قبلاً ذخیره شده است؛ نیازی به ثبت مجدد نیست.'
  :'کلید API هنوز تنظیم نشده است.';
$('apiKey').placeholder=apiKeyExists
  ?'کلید API قبلاً ذخیره شده؛ برای حفظ آن خالی بگذارید'
  :'کلید API را وارد کنید';
const index=cityList.findIndex(c=>c.name.toLowerCase()===String(d.city).toLowerCase());if(index>=0)$('citySelect').value=String(index);renderPages(d.pages)}catch(e){$('deviceStatus').textContent=e.message;$('keyState').textContent='دریافت وضعیت ناموفق بود.'}}
function renderPages(p){const names=pageNames;$('pages').innerHTML='';for(let i=0;i<4;i++){const div=document.createElement('div');div.className='page';div.innerHTML='<label class="check"><input type="checkbox" id="en'+i+'"> '+names[i]+'</label><input id="dur'+i+'" type="number" min="2" max="120">';$('pages').appendChild(div);$('en'+i).checked=!!p.enabled[i];$('dur'+i).value=p.duration[i]}
$('startPage').value=p.start;let html='';for(let i=0;i<4;i++){html+='<div><label>جایگاه '+(i+1)+'</label><select id="ord'+i+'">';for(let j=0;j<4;j++)html+='<option value="'+j+'">'+names[j]+'</option>';html+='</select></div>'}$('orderFields').innerHTML=html;for(let i=0;i<4;i++)$('ord'+i).value=p.order[i]}
async function saveKey(){
  const key=$('apiKey').value.trim();

  if(!key){
    $('keyMsg').innerHTML=apiKeyExists
      ?'<span class="good">کلید API قبلاً ذخیره شده است؛ نیازی به ثبت مجدد نیست.</span>'
      :'کلید API جدید وارد نشده است.';
    return;
  }

  try{
    await api('/api/key',{
      method:'POST',
      headers:{'Content-Type':'application/x-www-form-urlencoded'},
      body:new URLSearchParams({key})
    });

    $('apiKey').value='';
    apiKeyExists=true;
    $('apiKey').placeholder='کلید API قبلاً ذخیره شده؛ برای حفظ آن خالی بگذارید';
    $('keyMsg').innerHTML='<span class="good">کلید جدید با موفقیت ذخیره شد.</span>';
    $('keyState').textContent='✓ کلید API در دستگاه ذخیره شده است.';
  }catch(e){
    $('keyMsg').innerHTML='<span class="error">'+esc(e.message)+'</span>';
  }
}
async function saveSelectedCity(){const index=$('citySelect').value;if(index===''){ $('cityMsg').textContent='ابتدا یک شهر از فهرست انتخاب کنید.';return}const c=cityList[Number(index)];if(!c)return;if(!confirm('شهر '+c.fa+' ('+c.name+') انتخاب و ذخیره شود؟'))return;try{$('cityMsg').textContent='در حال ذخیره شهر و دریافت اطلاعات آب‌وهوا...';await api('/api/city',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:new URLSearchParams({name:c.name,country:'IR',lat:c.lat,lon:c.lon})});$('cityMsg').innerHTML='<span class="good">شهر ذخیره شد؛ به‌روزرسانی آب‌وهوا آغاز شد.</span>';loadStatus()}catch(e){$('cityMsg').innerHTML='<span class="error">'+esc(e.message)+'</span>'}}
async function saveManualCity(){const name=$('manualCityName').value.trim();const lat=$('manualCityLat').value;const lon=$('manualCityLon').value;const latitude=Number(lat);const longitude=Number(lon);if(!name){$('manualCityMsg').textContent='نام شهر یا موقعیت را وارد کنید.';return}if(lat===''||lon===''||!Number.isFinite(latitude)||!Number.isFinite(longitude)||latitude < -90||latitude > 90||longitude < -180||longitude > 180){$('manualCityMsg').textContent='عرض یا طول جغرافیایی معتبر نیست.';return}if(!confirm('موقعیت «'+name+'» با مختصات واردشده ذخیره شود؟'))return;try{$('manualCityMsg').textContent='در حال ذخیره موقعیت و دریافت اطلاعات آب‌وهوا...';await api('/api/city',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:new URLSearchParams({name,country:currentCountry,lat:String(latitude),lon:String(longitude)})});$('manualCityMsg').innerHTML='<span class="good">موقعیت ذخیره شد؛ به‌روزرسانی آب‌وهوا آغاز شد.</span>';loadStatus()}catch(e){$('manualCityMsg').innerHTML='<span class="error">'+esc(e.message)+'</span>'}}
async function restoreDefaults(){if(!confirm('تمام تنظیمات کاربر، کلید API و اطلاعات Wi-Fi پاک شوند؟ دستگاه پس از آن راه‌اندازی مجدد می‌شود.'))return;try{$('restoreMsg').textContent='در حال پاک‌سازی اطلاعات و راه‌اندازی مجدد...';await api('/api/restore',{method:'POST'});$('restoreMsg').textContent='اطلاعات پاک شد؛ دستگاه در حال راه‌اندازی مجدد است.'}catch(e){$('restoreMsg').innerHTML='<span class="error">'+esc(e.message)+'</span>'}}
async function savePages(){try{const p={start:$('startPage').value};for(let i=0;i<4;i++){p['enabled'+i]=$('en'+i).checked?'1':'0';p['duration'+i]=$('dur'+i).value;p['order'+i]=$('ord'+i).value}await api('/api/pages',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:new URLSearchParams(p)});$('pageMsg').innerHTML='<span class="good">تنظیمات صفحات ذخیره شد.</span>'}catch(e){$('pageMsg').innerHTML='<span class="error">'+esc(e.message)+'</span>'}}
function esc(s){return String(s??'').replace(/[&<>"']/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[c]))}
renderCityList();loadStatus();loadWeather();setInterval(loadWeather,15000);
</script>%VIRA_CUSTOM_SCRIPT%</body></html>
)VIRAHTML";
