<div align="center">

<img src="assets/ViraMedar_Weather_Banner.png" alt="ViraMedar Weather — کتابخانه نمایشگر هوشمند آب‌وهوا" width="100%">

# کتابخانه ViraMedar Weather

### راهکاری منعطف برای نمایش آب‌وهوا و داشبورد وب روی ESP8266

<p>
  <a href="https://github.com/admin3314/ViraMedar_Weather"><img src="https://img.shields.io/badge/Platform-ESP8266-0A84FF?style=for-the-badge&logo=esphome&logoColor=white" alt="ESP8266"></a>
  <a href="https://github.com/admin3314/ViraMedar_Weather/blob/main/library.properties"><img src="https://img.shields.io/badge/Version-1.1.0-00B8D9?style=for-the-badge" alt="نسخه 1.1.0"></a>
  <a href="https://github.com/admin3314/ViraMedar_Weather/blob/main/LICENSE"><img src="https://img.shields.io/badge/License-MIT-18A058?style=for-the-badge" alt="مجوز MIT"></a>
  <a href="https://github.com/admin3314/ViraMedar_Weather"><img src="https://img.shields.io/badge/Language-C%2B%2B-00599C?style=for-the-badge&logo=cplusplus&logoColor=white" alt="C++"></a>
</p>

**آب‌وهوای آنلاین، سنجش محیط داخلی و داشبوردی قابل توسعه**

[English](README.md) · [فارسی](README_FA.md) · [مثال اصلی](examples/SmartWeatherDisplay)

</div>

---

## معرفی

**ViraMedar Weather** کتابخانه‌ای برای ساخت ایستگاه هوشمند آب‌وهوا با استفاده از ESP8266 و برد Wemos D1 mini است. این کتابخانه نمایشگر OLED، سنسور داخلی اختیاری، اطلاعات آنلاین هواشناسی و داشبورد وب قابل تنظیم را در یک مجموعه یکپارچه ارائه می‌کند؛ در عین حال ساختار اسکچ اصلی را خوانا و قابل ویرایش نگه می‌دارد.

مدیریت داخلی نمایشگر، سنسور، Wi-Fi و وب‌سرور بر عهده کتابخانه است. تنظیمات سخت‌افزار و رفتار برنامه در اسکچ نمونه در اختیار شما قرار دارد.

## قابلیت‌ها در یک نگاه

| بخش | امکانات |
|---|---|
| <img src="https://img.shields.io/badge/01-Weather-0A84FF?style=flat-square" alt="هواشناسی"> | دریافت وضعیت فعلی و پیش‌بینی از OpenWeatherMap |
| <img src="https://img.shields.io/badge/02-Display-00B8D9?style=flat-square" alt="نمایشگر"> | صفحات OLED مدل SH1106 با وضوح ۱۲۸×۶۴ و تنظیم ترتیب نمایش |
| <img src="https://img.shields.io/badge/03-Web%20UI-7C5CFC?style=flat-square" alt="رابط وب"> | داشبورد مرورگر برای راه‌اندازی، تنظیمات و مشاهده اطلاعات |
| <img src="https://img.shields.io/badge/04-Sensors-18A058?style=flat-square" alt="سنسورها"> | سنجش اختیاری دما و رطوبت داخلی با SHT31 |
| <img src="https://img.shields.io/badge/05-Customization-FF9F0A?style=flat-square" alt="شخصی‌سازی"> | افزودن HTML، CSS و JavaScript اختصاصی |
| <img src="https://img.shields.io/badge/06-Memory%20Aware-64748B?style=flat-square" alt="مدیریت حافظه"> | منابع وب در PROGMEM و ارسال قطعه‌ای داشبورد |

## امکانات اصلی

- **آب‌وهوای آنلاین:** دریافت وضعیت فعلی و پیش‌بینی از سرویس OpenWeatherMap.
- **نمایشگر OLED:** پشتیبانی از SH1106 با وضوح ۱۲۸×۶۴ و قابلیت تنظیم پایه‌ها و آدرس I2C.
- **پایش محیط داخلی:** پشتیبانی اختیاری از سنسور دما و رطوبت SHT31.
- **نمایش پیش‌بینی:** نمودار تغییرات دمای ۲۴ ساعت آینده.
- **مدیریت صفحات:** تنظیم ترتیب صفحات OLED، مدت نمایش و صفحه شروع.
- **تنظیم موقعیت:** انتخاب شهر از فهرست داخلی یا ثبت مختصات به‌صورت دستی.
- **داشبورد تنظیمات:** مدیریت راه‌اندازی Wi-Fi، کلید API، موقعیت و تنظیمات دستگاه.
- **توسعه داشبورد:** افزودن HTML، CSS و JavaScript از طریق فایل `CustomWeb.h`.
- **بدون نیاز به LittleFS:** منابع داشبورد در حافظه برنامه قرار دارند.
- **توجه به محدودیت ESP8266:** محتوای داشبورد به‌صورت قطعه‌ای ارسال می‌شود تا تخصیص حافظه موقت کاهش یابد.

## سخت‌افزار موردنیاز

| قطعه | مشخصات / مقدار پیش‌فرض |
|---|---|
| کنترلر | ESP8266 — Wemos D1 mini |
| نمایشگر | OLED مدل SH1106 با وضوح ۱۲۸×۶۴ و I2C |
| آدرس OLED | `0x3C` |
| پایه SDA | `D2` |
| پایه SCL | `D1` |
| سنسور داخلی | SHT31 (اختیاری) |
| آدرس SHT31 | `0x44` |

### راهنمای اتصال

```text
Wemos D1 mini          SH1106 OLED
---------------------------------
3V3                    VCC
GND                    GND
D2                     SDA
D1                     SCL

Wemos D1 mini          SHT31 (اختیاری)
---------------------------------------
3V3                    VIN
GND                    GND
D2                     SDA
D1                     SCL
```

مدیریت آبجکت‌های OLED، SHT31، Wi-Fi و وب‌سرور بر عهده کتابخانه است. **برای سخت‌افزارهای مشترک آبجکت درایور تکراری ایجاد نکنید.**

## شروع سریع

۱. فایل ZIP کتابخانه را از مسیر **Arduino IDE → Sketch → Include Library → Add .ZIP Library** نصب کنید.

۲. وابستگی‌های درج‌شده در فایل [`library.properties`](library.properties) را نصب کنید.

۳. برد **Wemos D1 mini (ESP8266)** را انتخاب کنید.

۴. مثال **File → Examples → ViraMedar Weather → SmartWeatherDisplay** را باز کنید.

۵. تنظیمات سخت‌افزار و برنامه را در اسکچ نمونه انجام دهید.

۶. برنامه را آپلود کنید؛ سپس از طریق فرایند راه‌اندازی دستگاه متصل شوید و کلید API سرویس OpenWeatherMap و موقعیت را در داشبورد وارد کنید.

> پیشنهاد می‌شود کار را با مثال اصلی شروع کنید. پایه‌ها، آدرس‌ها، منطقه زمانی، فاصله به‌روزرسانی، آبجکت کتابخانه و افزونه وب در اسکچ نمونه قابل مشاهده و تنظیم هستند.

## توسعه داشبورد وب

فایل زیر را باز کنید:

```text
examples/SmartWeatherDisplay/CustomWeb.h
```

افزونه وب از سه بخش مستقل تشکیل شده است:

| تعریف | کاربرد |
|---|---|
| `CUSTOM_WEB_HTML` | افزودن ساختار HTML به داشبورد |
| `CUSTOM_WEB_CSS` | تعریف استایل‌های اختصاصی |
| `CUSTOM_WEB_JS` | افزودن رفتار و تعامل سمت مرورگر |

قالب اصلی برند، مسیرهای API سیستمی و فوتر تحت مدیریت هسته کتابخانه باقی می‌مانند. هنگام توسعه، شناسه عناصر سیستمی و مسیرهای `/api/...` را تغییر ندهید. هر بخش سفارشی را می‌توان مستقل و با قرار دادن اشاره‌گر آن روی `nullptr` در `VIRA_CUSTOM_WEB` غیرفعال کرد.

## ساختار عملکرد

```text
اسکچ کاربر
    │
    ├── تنظیم سخت‌افزار و پارامترهای برنامه
    │
    └── weather.begin()
             │
             ├── راه‌اندازی Wi-Fi و تنظیمات دستگاه
             ├── OLED و سنسور اختیاری SHT31
             ├── سرویس دریافت اطلاعات هواشناسی
             └── داشبورد وب
                      │
                      └── افزونه‌های CustomWeb.h

تابع loop()
    └── weather.update()
```

تنظیمات را پیش از فراخوانی `weather.begin()` اعمال کنید. تابع `weather.update()` باید به‌صورت پیوسته در `loop()` فراخوانی شود.

## وابستگی‌ها

وابستگی‌های موردنیاز در فایل [`library.properties`](library.properties) درج شده‌اند. وابستگی Wi-Fi باید رابط `ViraWC.h` مورد استفاده این کتابخانه را فراهم کند.

## ساختار مخزن

```text
ViraMedar_Weather/
├── examples/
│   └── SmartWeatherDisplay/
│       ├── CustomWeb.h
│       └── SmartWeatherDisplay.ino
├── src/
├── assets/
├── CHANGELOG.md
├── LICENSE
├── LICENSE_THINGPULSE.txt
├── THIRD_PARTY_NOTICES.txt
├── library.properties
├── README.md
└── README_FA.md
```

## تغییرات نسخه 1.1.0

- آماده‌سازی سورس، مثال‌ها و مشخصات کتابخانه برای انتشار عمومی.
- حذف کدهای کامنت‌شده قدیمی و توضیحات غیرضروری از فایل‌های کد.
- افزودن اعتبار ViraMedar در سورس‌ها و مثال‌های متعلق به پروژه.
- به‌روزرسانی مشخصات Arduino Library و مستندات انتشار.
- جایگزینی اطلاعات شخصی Wi-Fi، کلید API و مختصات با مقادیر قابل تنظیم در اسکچ نمونه.
- حفظ رفتار اجرایی نسخه 1.0.8، از جمله روش ارسال قطعه‌ای داشبورد.

تاریخچه کامل نسخه‌ها در فایل [`CHANGELOG.md`](CHANGELOG.md) قرار دارد.

## مجوز و حقوق اجزای ثالث

بخش‌های نوشته‌شده توسط ViraMedar تحت مجوز [MIT](LICENSE) منتشر می‌شوند. کدهای ثالث اعلان‌های مجوز اصلی خود را حفظ کرده‌اند. فایل‌های مشتق‌شده از ThingPulse متن مجوز MIT اصلی خود را دارند؛ برای جزئیات به [`LICENSE_THINGPULSE.txt`](LICENSE_THINGPULSE.txt) و [`THIRD_PARTY_NOTICES.txt`](THIRD_PARTY_NOTICES.txt) مراجعه کنید.

---

<div align="center">

**طراحی و توسعه: مصطفی میرموسوی (ویرامدار)**

[GitHub](https://github.com/admin3314) · [مخزن ViraMedar Weather](https://github.com/admin3314/ViraMedar_Weather)

**هوشمندتر بسازید؛ بهتر زندگی کنید.**

</div>
