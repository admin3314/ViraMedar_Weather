
#pragma once
// طراحی و برنامه‌نویسی: سید مصطفی میر موسوی | ViraMedar | @viramedar
#include <ViraMedar_Weather.h>

static const char CUSTOM_WEB_HTML[] PROGMEM = R"VIRACUSTOMHTML(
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
  <div id="forecastList" class="weather-list">
    <div class="weather-row">اطلاعاتی در دسترس نیست</div>
  </div>

  <h3 style="font-size:14px;margin:18px 0 8px">نمودار دمای ۲۴ ساعت آینده</h3>
  <div id="weatherChart" class="weather-chart"></div>
  <div id="weatherUpdated" class="weather-state">زمان دریافت: --</div>
</section>

<div class="settings-grid">

  <section class="card">
    <h2>انتخاب شهر</h2>

    <label for="citySelect">شهر موردنظر را از فهرست انتخاب کنید</label>
    <select id="citySelect">
      <option value="">در حال بارگذاری فهرست شهرها...</option>
    </select>

    <div class="status">
      فهرست شهرها داخل برنامه ذخیره شده است؛ مختصات هر شهر به‌صورت خودکار انتخاب می‌شود و برای یافتن شهر نیازی به اینترنت نیست.
    </div>

    <button type="button" onclick="saveSelectedCity()">انتخاب و ذخیره شهر</button>
    <div id="cityMsg" class="status"></div>

    <hr style="border:0;border-top:1px solid var(--line);margin:18px 0">

    <h2 style="font-size:15px">افزودن موقعیت دلخواه</h2>

    <div class="status">
      اگر شهر یا نقطه موردنظر در فهرست نیست، نام و مختصات آن را وارد کنید.
    </div>

    <label for="manualCityName">نام شهر یا موقعیت</label>
    <input id="manualCityName" type="text" maxlength="39" placeholder="مثلاً: Lahijan یا نام دلخواه">

    <div class="row">
      <div>
        <label for="manualCityLon">طول جغرافیایی (Longitude)</label>
        <input id="manualCityLon" type="number" step="any" min="-180" max="180" placeholder="مثلاً 50.0039">
      </div>

      <div>
        <label for="manualCityLat">عرض جغرافیایی (Latitude)</label>
        <input id="manualCityLat" type="number" step="any" min="-90" max="90" placeholder="مثلاً 37.2072">
      </div>
    </div>

    <div class="manual-location-actions">
      <button type="button" onclick="saveManualCity()">ذخیره موقعیت دستی</button>
      <button type="button" onclick="window.open('https://weather-maps.openweathermap.org/','_blank')">پیداکردن روی نقشه</button>
    </div>

    <div id="manualCityMsg" class="status"></div>
  </section>

  <section class="card">
    <h2>مدیریت صفحات OLED</h2>

    <div class="status">
      صفحات غیرفعال در چرخه نمایش شرکت نمی‌کنند.
      ترتیب با شماره جایگاه مشخص می‌شود.
    </div>

    <div id="pages" class="grid"></div>

    <label for="startPage">صفحه شروع</label>
    <select id="startPage">
      <option value="0">تاریخ و ساعت</option>
      <option value="1">آب‌وهوای فعلی</option>
      <option value="2">پیش‌بینی سه‌روزه</option>
      <option value="3">نمودار ۲۴ ساعته</option>
    </select>

    <label>ترتیب نمایش (صفحه در هر جایگاه)</label>
    <div class="grid" id="orderFields"></div>

    <button type="button" onclick="savePages()">ذخیره تنظیمات صفحات</button>
    <div id="pageMsg" class="status"></div>
  </section>

</div>

<section class="card key-card">
  <div class="key-heading">
    <h2>تنظیم کلید OpenWeatherMap</h2>
    <div id="keyState" class="key-state">در حال بررسی وضعیت کلید...</div>
  </div>

  <div class="key-actions">
    <button type="button" id="keyPanelButton" onclick="toggleKeyPanel()">تنظیم کلید API</button>
    <button type="button" id="showKeyButton" class="secondary" onclick="toggleStoredKey()">نمایش کلید ثبت‌شده</button>
  </div>

  <div id="keyPanel" class="key-panel" hidden>
    <label for="apiKey">کلید جدید OpenWeatherMap</label>
    <input id="apiKey" type="password" autocomplete="new-password" placeholder="کلید API را وارد کنید">
    <button type="button" onclick="saveKey()">ذخیره کلید</button>
    <div id="keyMsg" class="status"></div>
  </div>

  <div id="storedKeyPanel" class="stored-key-panel" hidden>
    <label>کلید ذخیره‌شده</label>
    <code id="storedApiKey"></code>
  </div>
</section>

<section class="card">
  <h2>بازنشانی کامل دستگاه</h2>
  <div class="status">
    با این کار کلید API، شهر و موقعیت ذخیره‌شده، تنظیمات صفحات و اطلاعات اتصال Wi‑Fi پاک می‌شوند. دستگاه راه‌اندازی مجدد شده و برای اتصال Wi‑Fi وارد حالت راه‌اندازی می‌شود.
  </div>
  <button type="button" class="danger" onclick="restoreDefaults()">RestoreDefault</button>
  <div id="restoreMsg" class="status"></div>
</section>

)VIRACUSTOMHTML";

static const char CUSTOM_WEB_CSS[] PROGMEM = R"VIRACUSTOMCSS(

.settings-grid {
  display: grid;
  grid-template-columns: minmax(0, 1.1fr) minmax(0, 0.9fr);
  gap: 10px;
  align-items: start;
  width: 100%;
  min-width: 0;
  box-sizing: border-box;
}

.settings-grid > .card {
  margin: 0;
  padding: 12px;
  min-width: 0;
  width: 100%;
  box-sizing: border-box;
}

.settings-grid .card h2 {
  margin-bottom: 7px;
}

.settings-grid select,
.settings-grid input {
  display: block;
  width: 100%;
  max-width: 100%;
  min-width: 0;
  box-sizing: border-box;
}

.settings-grid .row {
  display: grid;
  grid-template-columns: repeat(2, minmax(0, 1fr));
  gap: 8px;
  width: 100%;
  min-width: 0;
  box-sizing: border-box;
}

.settings-grid .row > div {
  width: 100%;
  min-width: 0;
  box-sizing: border-box;
}

.settings-grid .row input {
  width: 100%;
  min-width: 0;
  max-width: 100%;
  box-sizing: border-box;
}

.manual-location-actions {
  display: flex;
  gap: 8px;
  flex-wrap: wrap;
  width: 100%;
}

.manual-location-actions button {
  flex: 1 1 160px;
  min-width: 0;
  margin-top: 10px;
}

.settings-grid #pages {
  display: grid;
  grid-template-columns: repeat(2, minmax(0, 1fr));
  gap: 8px;
  width: 100%;
  min-width: 0;
}

.settings-grid .page {
  min-width: 0;
  width: 100%;
  padding: 7px;
  box-sizing: border-box;
}

.settings-grid .page label {
  margin: 3px 0;
}

.settings-grid .page input[type="number"] {
  width: 100%;
  min-width: 0;
  padding: 7px;
  box-sizing: border-box;
}

.settings-grid #orderFields {
  display: grid;
  grid-template-columns: repeat(2, minmax(0, 1fr));
  gap: 8px;
  width: 100%;
  min-width: 0;
  box-sizing: border-box;
}

.settings-grid #orderFields > * {
  width: 100%;
  min-width: 0;
  box-sizing: border-box;
}

.settings-grid #orderFields label {
  display: block;
  width: 100%;
  margin: 3px 0 6px;
  box-sizing: border-box;
}

.settings-grid #orderFields select {
  display: block;
  width: 100%;
  min-width: 0;
  max-width: 100%;
  margin: 0;
  box-sizing: border-box;
}

.key-card {
  margin-top: 10px;
}

.key-heading {
  display: flex;
  align-items: center;
  justify-content: space-between;
  gap: 10px;
  flex-wrap: wrap;
}

.key-heading h2 {
  margin: 0;
}

.key-state {
  font-size: 13px;
  font-weight: bold;
}

.key-actions {
  display: flex;
  gap: 9px;
  flex-wrap: wrap;
}

.key-panel,
.stored-key-panel {
  margin-top: 12px;
  padding: 12px;
  border: 1px solid var(--line);
  border-radius: 10px;
  background: #10232e;
}

.key-panel input {
  display: block;
  width: 100%;
  box-sizing: border-box;
}

.stored-key-panel code {
  display: block;
  direction: ltr;
  text-align: left;
  overflow-wrap: anywhere;
  padding: 9px;
  border-radius: 7px;
  background: #0e1921;
  color: var(--txt);
}

@media(max-width:700px) {
  .settings-grid {
    grid-template-columns: 1fr;
  }

  .settings-grid #orderFields {
    grid-template-columns: repeat(2, minmax(0, 1fr));
  }
}

#vmCustomPanel .vm-custom-grid {
  display: grid;
  grid-template-columns: repeat(2, minmax(0, 1fr));
  gap: 10px;
  margin-top: 14px;
}

#vmCustomPanel .vm-custom-item {
  display: flex;
  flex-direction: column;
  gap: 5px;
  padding: 12px;
  border: 1px solid var(--line);
  border-radius: 10px;
  background: #10232e;
}

#vmCustomPanel .vm-custom-item span {
  color: var(--muted);
}

#vmCustomPanel button {
  margin-top: 12px;
}

@media(max-width:540px) {
  #vmCustomPanel .vm-custom-grid {
    grid-template-columns: 1fr;
  }
}

)VIRACUSTOMCSS";

static const char CUSTOM_WEB_JS[] PROGMEM = R"VIRACUSTOMJS(

(function () {
  const button = document.getElementById('vmCustomButton');
  const message = document.getElementById('vmCustomMessage');

  if (button && message) {
    button.addEventListener('click', function () {
      message.textContent = 'JavaScript اختصاصی با موفقیت اجرا شد.';
    });
  }

})();
)VIRACUSTOMJS";

static const ViraWeatherWebExtension VIRA_CUSTOM_WEB = {
  CUSTOM_WEB_HTML,
  CUSTOM_WEB_CSS,
  CUSTOM_WEB_JS
};
