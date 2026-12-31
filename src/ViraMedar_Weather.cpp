#include <Arduino.h>
// طراحی و برنامه‌نویسی: سید مصطفی میر موسوی | ViraMedar | @viramedar
#include <ESP8266WiFi.h>
#include <Wire.h>
#include <U8g2lib.h>
#include <time.h>
#include <OpenWeatherMapCurrent.h>
#include <OpenWeatherMapForecast.h>
#include <Adafruit_SHT31.h>
#include <ESPAsyncWebServer.h>
#include <ViraWC.h>
#include <EEPROM.h>
#include <ArduinoJson.h>

String OWM_API_KEY = "";
float CITY_LAT = 0.0;
float CITY_LON = 0.0;

static uint32_t WEATHER_UPDATE_INTERVAL = 20UL * 60UL * 1000UL;
static uint8_t WEATHER_I2C_SDA_PIN = D2;
static uint8_t WEATHER_I2C_SCL_PIN = D1;
static uint8_t WEATHER_OLED_ADDRESS = 0x3C;
static uint8_t WEATHER_SHT31_ADDRESS = 0x44;
static long GMT_OFFSET_SECONDS = 3L * 3600L + 30L * 60L;
static int DAYLIGHT_OFFSET_SECONDS = 0;

static const uint8_t FORECAST_COUNT = 3;
static const bool IS_METRIC = true;

U8G2_SH1106_128X64_NONAME_F_HW_I2C oled(U8G2_R0, U8X8_PIN_NONE);
AsyncWebServer server(80);

Adafruit_SHT31 sht31 = Adafruit_SHT31();

bool indoorSensorReady = false;
bool indoorDataValid = false;

float indoorTemperature = 0.0;
float indoorHumidity = 0.0;

uint32_t lastIndoorRead = 0;
static const uint32_t INDOOR_UPDATE_INTERVAL = 5000UL;
static const uint16_t PAGE_SETTINGS_EEPROM_ADDR = 160;

OpenWeatherMapCurrent weatherClient;
OpenWeatherMapCurrentData currentWeather;
OpenWeatherMapForecast forecastClient;
OpenWeatherMapForecastData forecasts[FORECAST_COUNT];

static const uint8_t CHART_POINTS = 8;

OpenWeatherMapForecast chartForecastClient;
OpenWeatherMapForecastData chartForecasts[CHART_POINTS];

bool chartForecastValid = false;
uint8_t chartForecastItems = 0;

bool currentWeatherValid = false;
bool forecastValid = false;
bool ntpStarted = false;
bool weatherUpdateAttempted = false;
bool openWeatherOnline = false;
bool weatherRefreshRequested = false;
bool pageRedrawRequested = false;
uint8_t forecastItems = 0;
uint8_t activePage = 0;
uint32_t lastWeatherUpdate = 0;
uint32_t currentWeatherUpdatedAt = 0;
uint32_t forecastUpdatedAt = 0;
uint32_t chartForecastUpdatedAt = 0;
uint32_t indoorDataUpdatedAt = 0;
uint32_t lastPageChange = 0;
uint32_t lastScreenDraw = 0;

struct PageSettings {
  uint16_t magic;
  uint8_t version;
  uint8_t enabled[4];
  uint8_t order[4];
  uint8_t durationSeconds[4];
  uint8_t startPage;
};

static const uint16_t PAGE_SETTINGS_MAGIC = 0x564D;
static const uint8_t PAGE_SETTINGS_VERSION = 1;

PageSettings pageSettings;

static const uint16_t WEATHER_SETTINGS_EEPROM_ADDR = 200;
static const uint16_t WEATHER_SETTINGS_MAGIC = 0x574D;
static const uint8_t WEATHER_SETTINGS_VERSION = 1;

struct WeatherSettings {
  uint16_t magic;
  uint8_t version;

  char apiKey[65];
  char city[40];
  char country[3];

  float latitude;
  float longitude;
};

WeatherSettings weatherSettings;

void setDefaultWeatherSettings() {
  memset(&weatherSettings, 0, sizeof(weatherSettings));

  weatherSettings.magic = WEATHER_SETTINGS_MAGIC;
  weatherSettings.version = WEATHER_SETTINGS_VERSION;

  OWM_API_KEY = "";
  CITY_LAT = 0.0;
  CITY_LON = 0.0;
  weatherSettings.apiKey[0] = '\0';
  weatherSettings.city[0] = '\0';
  weatherSettings.country[0] = '\0';
  weatherSettings.latitude = 0.0;
  weatherSettings.longitude = 0.0;
}

bool validateWeatherSettings() {
  if (weatherSettings.magic != WEATHER_SETTINGS_MAGIC ||
      weatherSettings.version != WEATHER_SETTINGS_VERSION) {
    return false;
  }

  weatherSettings.apiKey[sizeof(weatherSettings.apiKey) - 1] = '\0';
  weatherSettings.city[sizeof(weatherSettings.city) - 1] = '\0';
  weatherSettings.country[sizeof(weatherSettings.country) - 1] = '\0';

  if (weatherSettings.latitude < -90 ||
      weatherSettings.latitude > 90 ||
      isnan(weatherSettings.latitude)) {
    return false;
  }

  if (weatherSettings.longitude < -180 ||
      weatherSettings.longitude > 180 ||
      isnan(weatherSettings.longitude)) {
    return false;
  }

  return true;
}

bool saveWeatherSettings() {
  EEPROM.begin(512);
  EEPROM.put(WEATHER_SETTINGS_EEPROM_ADDR, weatherSettings);

  bool result = EEPROM.commit();

  EEPROM.end();

  if (result) {
    Serial.println(F("Weather settings saved."));
  } else {
    Serial.println(F("Weather settings save failed!"));
  }

  return result;
}

void loadWeatherSettings() {
  EEPROM.begin(512);

  EEPROM.get(WEATHER_SETTINGS_EEPROM_ADDR, weatherSettings);

  EEPROM.end();

  if (!validateWeatherSettings()) {
    Serial.println(F("Invalid weather settings. Loading defaults."));

    setDefaultWeatherSettings();
    saveWeatherSettings();
  } else {
    Serial.println(F("Saved weather settings loaded."));
  }

  OWM_API_KEY = String(weatherSettings.apiKey);
  CITY_LAT = weatherSettings.latitude;
  CITY_LON = weatherSettings.longitude;

  Serial.print(F("Weather city: "));
  Serial.println(weatherSettings.city);

  Serial.print(F("Latitude: "));
  Serial.println(CITY_LAT, 6);

  Serial.print(F("Longitude: "));
  Serial.println(CITY_LON, 6);
}

const char* WEEKDAYS[] = {"SUN", "MON", "TUE", "WED", "THU", "FRI", "SAT"};

void setDefaultWeatherSettings();
bool validateWeatherSettings();
bool saveWeatherSettings();
void loadWeatherSettings();
void setDefaultPageSettings();
bool validatePageSettings();
void savePageSettings();
void loadPageSettings();
uint8_t getFirstEnabledPage();
uint8_t getNextEnabledPage(uint8_t currentPage);
void registerWeatherWebRoutes();
void updateIndoorSensor();
void updateWeather();
void drawCityName();
void drawHeader();
void drawScreen();
void drawDateTimePage();
void drawCurrentWeatherPage();
void drawForecastPage();
void drawTemperatureChartPage();
void drawPageIndicators();
void drawFooter();
void drawWeatherIcon(int16_t x, int16_t y, const String& iconCode, uint8_t size);
void drawSun(int16_t x, int16_t y, uint8_t size);
void drawMoon(int16_t x, int16_t y, uint8_t size);
void drawCloudShape(int16_t x, int16_t y, uint8_t size);
void drawOvercast(int16_t x, int16_t y, uint8_t size);
void drawCloud(int16_t x, int16_t y, uint8_t size);
void drawRain(int16_t x, int16_t y, uint8_t size);
void drawShowers(int16_t x, int16_t y, uint8_t size);
void drawHollowRaindrop(int16_t x, int16_t y, uint8_t r);
void drawSnow(int16_t x, int16_t y, uint8_t size);
void drawThunder(int16_t x, int16_t y, uint8_t size);
void drawFog(int16_t x, int16_t y, uint8_t size);
static void weatherBeginInternal();
static void weatherUpdateInternal();

void setDefaultPageSettings() {
  pageSettings.magic = PAGE_SETTINGS_MAGIC;
  pageSettings.version = PAGE_SETTINGS_VERSION;

  for (uint8_t i = 0; i < 4; i++) {
    pageSettings.enabled[i] = 1;
    pageSettings.order[i] = i;
    pageSettings.durationSeconds[i] = 8;
  }

  pageSettings.startPage = 0;
}

bool validatePageSettings() {
  if (pageSettings.magic != PAGE_SETTINGS_MAGIC ||
      pageSettings.version != PAGE_SETTINGS_VERSION) {
    return false;
  }

  if (pageSettings.startPage >= 4) {
    return false;
  }

  bool found[4] = {false, false, false, false};
  bool atLeastOneEnabled = false;

  for (uint8_t i = 0; i < 4; i++) {
    if (pageSettings.order[i] >= 4 ||
        found[pageSettings.order[i]]) {
      return false;
    }

    found[pageSettings.order[i]] = true;

    if (pageSettings.enabled[i] > 1) {
      return false;
    }

    if (pageSettings.durationSeconds[i] < 2 ||
        pageSettings.durationSeconds[i] > 120) {
      return false;
    }

    if (pageSettings.enabled[i]) {
      atLeastOneEnabled = true;
    }
  }

  return atLeastOneEnabled;
}

void savePageSettings() {
  EEPROM.begin(512);

  EEPROM.put(PAGE_SETTINGS_EEPROM_ADDR, pageSettings);

  EEPROM.commit();
  EEPROM.end();
}

void loadPageSettings() {
  EEPROM.begin(512);

  EEPROM.get(PAGE_SETTINGS_EEPROM_ADDR, pageSettings);

  EEPROM.end();

  if (!validatePageSettings()) {
    setDefaultPageSettings();
    savePageSettings();

    Serial.println(F("Default page settings loaded."));
  } else {
    Serial.println(F("Saved page settings loaded."));
  }
}

uint8_t getFirstEnabledPage() {
  if (pageSettings.enabled[pageSettings.startPage]) {
    return pageSettings.startPage;
  }

  for (uint8_t i = 0; i < 4; i++) {
    uint8_t page = pageSettings.order[i];

    if (pageSettings.enabled[page]) {
      return page;
    }
  }

  return 0;
}

uint8_t getNextEnabledPage(uint8_t currentPage) {
  uint8_t currentPosition = 0;

  for (uint8_t i = 0; i < 4; i++) {
    if (pageSettings.order[i] == currentPage) {
      currentPosition = i;
      break;
    }
  }

  for (uint8_t step = 1; step <= 4; step++) {
    uint8_t position = (currentPosition + step) % 4;
    uint8_t page = pageSettings.order[position];

    if (pageSettings.enabled[page]) {
      return page;
    }
  }

  return currentPage;
}

#include "vmw_6f2a.h"

static String customWebHtml;
static String customWebCss;
static String customWebJs;

struct VMWDashboardSegment {
  const uint8_t *data;
  size_t length;
  bool fromProgmem;
};

struct VMWDashboardStreamState {
  VMWDashboardSegment segments[11];
  uint8_t segmentIndex;
  size_t segmentOffset;
};

static const char VMW_CUSTOM_STYLE_OPEN[] PROGMEM = "<style id=\"vira-custom-style\">";
static const char VMW_CUSTOM_STYLE_CLOSE[] PROGMEM = "</style>";
static const char VMW_CUSTOM_SCRIPT_OPEN[] PROGMEM = "<script id=\"vira-custom-script\">";
static const char VMW_CUSTOM_SCRIPT_CLOSE[] PROGMEM = "</script>";

void registerWeatherWebRoutes() {
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request) {

    const char *page = VMW_INTERNAL_PAGE;
    const char *headMarker = strstr(page, "%VIRA_CUSTOM_HEAD%");
    const char *bodyMarker = strstr(page, "%VIRA_CUSTOM_BODY%");
    const char *scriptMarker = strstr(page, "%VIRA_CUSTOM_SCRIPT%");

    if (!headMarker || !bodyMarker || !scriptMarker ||
        headMarker >= bodyMarker || bodyMarker >= scriptMarker) {
      request->send(500, "text/plain; charset=utf-8", "Dashboard template error");
      return;
    }

    VMWDashboardStreamState state = {};
    uint8_t n = 0;
    const char *afterHead = headMarker + strlen("%VIRA_CUSTOM_HEAD%");
    const char *afterBody = bodyMarker + strlen("%VIRA_CUSTOM_BODY%");
    const char *afterScript = scriptMarker + strlen("%VIRA_CUSTOM_SCRIPT%");

    state.segments[n++] = { reinterpret_cast<const uint8_t *>(page),
                            static_cast<size_t>(headMarker - page), true };
    state.segments[n++] = { reinterpret_cast<const uint8_t *>(VMW_CUSTOM_STYLE_OPEN),
                            strlen_P(VMW_CUSTOM_STYLE_OPEN), true };
    if (customWebCss.length())
      state.segments[n++] = { reinterpret_cast<const uint8_t *>(customWebCss.c_str()),
                              customWebCss.length(), false };
    state.segments[n++] = { reinterpret_cast<const uint8_t *>(VMW_CUSTOM_STYLE_CLOSE),
                            strlen_P(VMW_CUSTOM_STYLE_CLOSE), true };
    state.segments[n++] = { reinterpret_cast<const uint8_t *>(afterHead),
                            static_cast<size_t>(bodyMarker - afterHead), true };
    if (customWebHtml.length())
      state.segments[n++] = { reinterpret_cast<const uint8_t *>(customWebHtml.c_str()),
                              customWebHtml.length(), false };
    state.segments[n++] = { reinterpret_cast<const uint8_t *>(afterBody),
                            static_cast<size_t>(scriptMarker - afterBody), true };
    state.segments[n++] = { reinterpret_cast<const uint8_t *>(VMW_CUSTOM_SCRIPT_OPEN),
                            strlen_P(VMW_CUSTOM_SCRIPT_OPEN), true };
    if (customWebJs.length())
      state.segments[n++] = { reinterpret_cast<const uint8_t *>(customWebJs.c_str()),
                              customWebJs.length(), false };
    state.segments[n++] = { reinterpret_cast<const uint8_t *>(VMW_CUSTOM_SCRIPT_CLOSE),
                            strlen_P(VMW_CUSTOM_SCRIPT_CLOSE), true };
    state.segments[n++] = { reinterpret_cast<const uint8_t *>(afterScript),
                            strlen(afterScript), true };

    AsyncWebServerResponse *response = request->beginChunkedResponse(
      "text/html; charset=utf-8",
      [state](uint8_t *buffer, size_t maxLen, size_t index) mutable -> size_t {
        (void)index;
        size_t written = 0;
        while (written < maxLen && state.segmentIndex < 11) {
          const VMWDashboardSegment &segment = state.segments[state.segmentIndex];
          const size_t remaining = segment.length - state.segmentOffset;
          if (!remaining) {
            ++state.segmentIndex;
            state.segmentOffset = 0;
            continue;
          }
          const size_t amount = (remaining < (maxLen - written))
            ? remaining : (maxLen - written);
          if (segment.fromProgmem) {
            memcpy_P(buffer + written, segment.data + state.segmentOffset, amount);
          } else {
            memcpy(buffer + written, segment.data + state.segmentOffset, amount);
          }
          written += amount;
          state.segmentOffset += amount;
        }
        return written;
      }
    );
    request->send(response);
  });

  server.on("/api/weather", HTTP_GET, [](AsyncWebServerRequest *request) {
    DynamicJsonDocument doc(4096);
    const uint32_t now = millis();

    doc["city"] = weatherSettings.city;
    doc["country"] = weatherSettings.country;
    doc["wifi"] = WiFi.status() == WL_CONNECTED;

    JsonObject current = doc.createNestedObject("current");
    current["valid"] = currentWeatherValid;
    current["stale"] = currentWeatherUpdatedAt == 0 ||
      (uint32_t)(now - currentWeatherUpdatedAt) > 40UL * 60UL * 1000UL;
    current["ageSeconds"] = currentWeatherUpdatedAt == 0 ? 0 :
      (uint32_t)(now - currentWeatherUpdatedAt) / 1000UL;
    if (currentWeatherValid) {
      current["temperature"] = currentWeather.temp;
      current["humidity"] = currentWeather.humidity;
      current["icon"] = currentWeather.icon;
      current["city"] = currentWeather.cityName;
    }

    JsonObject indoor = doc.createNestedObject("indoor");
    indoor["valid"] = indoorDataValid;
    indoor["stale"] = indoorDataUpdatedAt == 0 ||
      (uint32_t)(now - indoorDataUpdatedAt) > 30000UL;
    indoor["ageSeconds"] = indoorDataUpdatedAt == 0 ? 0 :
      (uint32_t)(now - indoorDataUpdatedAt) / 1000UL;
    if (indoorDataValid) {
      indoor["temperature"] = indoorTemperature;
      indoor["humidity"] = indoorHumidity;
    }

    JsonObject forecast = doc.createNestedObject("forecast");
    forecast["valid"] = forecastValid;
    forecast["stale"] = forecastUpdatedAt == 0 ||
      (uint32_t)(now - forecastUpdatedAt) > 40UL * 60UL * 1000UL;
    forecast["ageSeconds"] = forecastUpdatedAt == 0 ? 0 :
      (uint32_t)(now - forecastUpdatedAt) / 1000UL;
    JsonArray forecastList = forecast.createNestedArray("items");
    if (forecastValid) {
      for (uint8_t i = 0; i < forecastItems && i < FORECAST_COUNT; i++) {
        JsonObject item = forecastList.createNestedObject();
        item["time"] = (uint32_t)forecasts[i].observationTime;
        item["temperature"] = forecasts[i].temp;
        item["icon"] = forecasts[i].icon;
      }
    }

    JsonObject chart = doc.createNestedObject("chart");
    chart["valid"] = chartForecastValid;
    chart["stale"] = chartForecastUpdatedAt == 0 ||
      (uint32_t)(now - chartForecastUpdatedAt) > 40UL * 60UL * 1000UL;
    chart["ageSeconds"] = chartForecastUpdatedAt == 0 ? 0 :
      (uint32_t)(now - chartForecastUpdatedAt) / 1000UL;
    JsonArray chartList = chart.createNestedArray("items");
    if (chartForecastValid) {
      for (uint8_t i = 0; i < chartForecastItems && i < CHART_POINTS; i++) {
        JsonObject item = chartList.createNestedObject();
        item["time"] = (uint32_t)chartForecasts[i].observationTime;
        item["temperature"] = chartForecasts[i].temp;
      }
    }

    String output;
    serializeJson(doc, output);
    request->send(200, "application/json; charset=utf-8", output);
  });

  server.on("/api/status", HTTP_GET, [](AsyncWebServerRequest *request) {
    DynamicJsonDocument doc(1024);
    doc["city"] = weatherSettings.city;
    doc["country"] = weatherSettings.country;
    doc["hasApiKey"] = strlen(weatherSettings.apiKey) > 0;
    doc["wifi"] = WiFi.status() == WL_CONNECTED;
    JsonObject pages = doc.createNestedObject("pages");
    JsonArray enabled = pages.createNestedArray("enabled");
    JsonArray duration = pages.createNestedArray("duration");
    JsonArray order = pages.createNestedArray("order");
    for (uint8_t i = 0; i < 4; i++) {
      enabled.add(pageSettings.enabled[i]);
      duration.add(pageSettings.durationSeconds[i]);
      order.add(pageSettings.order[i]);
    }
    pages["start"] = pageSettings.startPage;
    String output;
    serializeJson(doc, output);
    request->send(200, "application/json; charset=utf-8", output);
  });

  server.on("/api/key", HTTP_GET, [](AsyncWebServerRequest *request) {
    if (weatherSettings.apiKey[0] == '\0') {
      request->send(404, "text/plain; charset=utf-8", "کلید API ثبت نشده است");
      return;
    }
    AsyncWebServerResponse *response = request->beginResponse(
      200, "text/plain; charset=utf-8", String(weatherSettings.apiKey)
    );
    response->addHeader("Cache-Control", "no-store, no-cache, must-revalidate");
    response->addHeader("Pragma", "no-cache");
    request->send(response);
  });

  server.on("/api/key", HTTP_POST, [](AsyncWebServerRequest *request) {
    if (!request->hasParam("key", true)) {
      request->send(400, "application/json", "{\"error\":\"کلید API ارسال نشده است\"}");
      return;
    }
    String key = request->getParam("key", true)->value();
    key.trim();
    if (key.length() < 10 || key.length() >= sizeof(weatherSettings.apiKey)) {
      request->send(400, "application/json", "{\"error\":\"طول کلید API معتبر نیست\"}");
      return;
    }
    memset(weatherSettings.apiKey, 0, sizeof(weatherSettings.apiKey));
    key.toCharArray(weatherSettings.apiKey, sizeof(weatherSettings.apiKey));
    OWM_API_KEY = key;
    if (!saveWeatherSettings()) {
      request->send(500, "application/json", "{\"error\":\"ذخیره کلید در EEPROM ناموفق بود\"}");
      return;
    }
    weatherRefreshRequested = true;
    request->send(200, "application/json", "{\"ok\":true}");
  });

  server.on("/api/city", HTTP_POST, [](AsyncWebServerRequest *request) {
    if (!request->hasParam("name", true) || !request->hasParam("country", true) ||
        !request->hasParam("lat", true) || !request->hasParam("lon", true)) {
      request->send(400, "application/json", "{\"error\":\"اطلاعات شهر ناقص است\"}");
      return;
    }
    String name = request->getParam("name", true)->value();
    String country = request->getParam("country", true)->value();
    String latText = request->getParam("lat", true)->value();
    String lonText = request->getParam("lon", true)->value();
    char *latEnd = nullptr;
    char *lonEnd = nullptr;
    double latValue = strtod(latText.c_str(), &latEnd);
    double lonValue = strtod(lonText.c_str(), &lonEnd);
    if (name.length() == 0 || name.length() >= sizeof(weatherSettings.city) ||
        country.length() != 2 || latText.length() == 0 || lonText.length() == 0 ||
        latEnd == latText.c_str() || *latEnd != '\0' ||
        lonEnd == lonText.c_str() || *lonEnd != '\0' ||
        !isfinite(latValue) || !isfinite(lonValue) ||
        latValue < -90 || latValue > 90 || lonValue < -180 || lonValue > 180) {
      request->send(400, "application/json", "{\"error\":\"اطلاعات شهر معتبر نیست\"}");
      return;
    }
    float lat = (float)latValue;
    float lon = (float)lonValue;
    memset(weatherSettings.city, 0, sizeof(weatherSettings.city));
    memset(weatherSettings.country, 0, sizeof(weatherSettings.country));
    name.toCharArray(weatherSettings.city, sizeof(weatherSettings.city));
    country.toUpperCase();
    country.toCharArray(weatherSettings.country, sizeof(weatherSettings.country));
    weatherSettings.latitude = lat;
    weatherSettings.longitude = lon;
    if (!saveWeatherSettings()) {
      request->send(500, "application/json", "{\"error\":\"ذخیره شهر در EEPROM ناموفق بود\"}");
      return;
    }
    OWM_API_KEY = String(weatherSettings.apiKey);
    CITY_LAT = lat;
    CITY_LON = lon;
    weatherRefreshRequested = true;
    request->send(200, "application/json", "{\"ok\":true}");
  });

  server.on("/api/restore", HTTP_POST, [](AsyncWebServerRequest *request) {
    
    memset(&weatherSettings, 0, sizeof(weatherSettings));
    weatherSettings.magic = WEATHER_SETTINGS_MAGIC;
    weatherSettings.version = WEATHER_SETTINGS_VERSION;
    weatherSettings.city[0] = '\0';
    weatherSettings.country[0] = '\0';
    weatherSettings.latitude = 0.0;
    weatherSettings.longitude = 0.0;
    OWM_API_KEY = "";
    CITY_LAT = weatherSettings.latitude;
    CITY_LON = weatherSettings.longitude;
    saveWeatherSettings();

    setDefaultPageSettings();
    savePageSettings();

    request->send(200, "application/json; charset=utf-8", "{\"ok\":true}");
    delay(500);
    ViraWC.factoryReset();
  });

  server.on("/api/pages", HTTP_POST, [](AsyncWebServerRequest *request) {
    PageSettings updated = pageSettings;
    if (!request->hasParam("start", true)) {
      request->send(400, "application/json", "{\"error\":\"صفحه شروع ارسال نشده است\"}");
      return;
    }
    updated.startPage = request->getParam("start", true)->value().toInt();
    for (uint8_t i = 0; i < 4; i++) {
      String en = "enabled" + String(i);
      String du = "duration" + String(i);
      String ordParam = "order" + String(i);
      if (!request->hasParam(en.c_str(), true) || !request->hasParam(du.c_str(), true) || !request->hasParam(ordParam.c_str(), true)) {
        request->send(400, "application/json", "{\"error\":\"تنظیمات یکی از صفحات ناقص است\"}");
        return;
      }
      updated.enabled[i] = request->getParam(en.c_str(), true)->value().toInt() ? 1 : 0;
      updated.durationSeconds[i] = request->getParam(du.c_str(), true)->value().toInt();
      updated.order[i] = request->getParam(ordParam.c_str(), true)->value().toInt();
    }
    bool valid = updated.startPage < 4;
    bool seen[4] = {false, false, false, false};
    bool anyEnabled = false;
    for (uint8_t i = 0; i < 4; i++) {
      if (updated.order[i] >= 4 || seen[updated.order[i]] ||
          updated.durationSeconds[i] < 2 || updated.durationSeconds[i] > 120 ||
          updated.enabled[i] > 1) valid = false;
      else seen[updated.order[i]] = true;
      if (updated.enabled[i]) anyEnabled = true;
    }
    if (!anyEnabled) valid = false;
    if (!valid) {
      request->send(400, "application/json", "{\"error\":\"تنظیمات صفحات معتبر نیست؛ ترتیب باید یکتا و مدت ۲ تا ۱۲۰ ثانیه باشد\"}");
      return;
    }
    pageSettings = updated;
    savePageSettings();
    pageRedrawRequested = true;
    request->send(200, "application/json", "{\"ok\":true}");
  });
}

static void weatherBeginInternal() {
  Serial.begin(115200);
  Serial.println();
  Serial.println(F("ViraMedar Weather Graphics"));

  loadWeatherSettings();

  Wire.begin(WEATHER_I2C_SDA_PIN, WEATHER_I2C_SCL_PIN);
  indoorSensorReady = sht31.begin(WEATHER_SHT31_ADDRESS);
  if (indoorSensorReady) {
    Serial.println(F("SHT31 initialized successfully"));
  } else {
    Serial.println(F("SHT31 initialization failed!"));
  }
  
  oled.setI2CAddress(WEATHER_OLED_ADDRESS << 1);
  oled.begin();

  oled.setContrast(255);
  oled.clearBuffer();
  oled.setFont(u8g2_font_6x12_tf);
  oled.drawStr(12, 25, "ViraMedar Weather");
  oled.drawStr(25, 43, "Starting...");
  oled.sendBuffer();

  weatherClient.setMetric(IS_METRIC);
  
  weatherClient.setLanguage("en");
  forecastClient.setMetric(IS_METRIC);
  forecastClient.setLanguage("fa");
  chartForecastClient.setMetric(IS_METRIC);
  chartForecastClient.setLanguage("fa");

  loadPageSettings();
  activePage = getFirstEnabledPage();

  ViraWC.begin();

  ViraWC.attach(server);
  registerWeatherWebRoutes();
  ViraWC.setAPName("ViraMedar Weather");

  Serial.println(ViraWC.libver());

  if (!ViraWC.connect()) {
    delay(1000);
    ViraWC.startAP();
  }

  Serial.println(ViraWC.getConnectionS());

  Serial.print("Network IP: ");
  Serial.println(ViraWC.getIP());

  server.begin();

  if (ViraWC.connected()) {
    configTime(GMT_OFFSET_SECONDS, DAYLIGHT_OFFSET_SECONDS,
              "pool.ntp.org", "time.nist.gov");

    ntpStarted = true;
    updateWeather();
  }

  lastPageChange = millis();
  drawScreen();
}

static void weatherUpdateInternal() {
  const uint32_t nowMs = millis();

  if (nowMs - lastIndoorRead >= INDOOR_UPDATE_INTERVAL) {
    lastIndoorRead = nowMs;
    updateIndoorSensor();
  }

  if (!ViraWC.connected()) {
    openWeatherOnline = false;
  }
  else if (!ntpStarted) {
    configTime(GMT_OFFSET_SECONDS, DAYLIGHT_OFFSET_SECONDS,
              "pool.ntp.org", "time.nist.gov");
    ntpStarted = true;
  }

  if (pageRedrawRequested) {
    pageRedrawRequested = false;
    activePage = getFirstEnabledPage();
    lastPageChange = nowMs;
    drawScreen();
  }

  if (ViraWC.connected() &&
      (weatherRefreshRequested || !weatherUpdateAttempted || nowMs - lastWeatherUpdate >= WEATHER_UPDATE_INTERVAL)) {
    weatherRefreshRequested = false;
    updateWeather();
  }

  uint32_t currentPageInterval =
  (uint32_t)pageSettings.durationSeconds[activePage] * 1000UL;

  if (nowMs - lastPageChange >= currentPageInterval) {

    uint8_t nextPage = getNextEnabledPage(activePage);

    if (nextPage != activePage) {
      activePage = nextPage;
      lastPageChange = nowMs;
      drawScreen();
    }
  }

  if (nowMs - lastScreenDraw >= 1000UL) {
    lastScreenDraw = nowMs;
    drawScreen();
  }

  delay(10);
}

void updateIndoorSensor() {
  if (!indoorSensorReady) return;

  float temperature = sht31.readTemperature();
  float humidity = sht31.readHumidity();

  if (isnan(temperature) || isnan(humidity)) {
    Serial.println(F("SHT31 reading failed!"));
    return;
  }

  indoorTemperature = temperature;
  indoorHumidity = humidity;
  indoorDataValid = true;
  indoorDataUpdatedAt = millis();

  Serial.printf(
    "Indoor Temperature: %.1f C | Humidity: %.1f %%\n",
    indoorTemperature,
    indoorHumidity
  );
}

void updateWeather() {
  if (WiFi.status() != WL_CONNECTED) return;

  if (OWM_API_KEY.length() < 10 || weatherSettings.city[0] == '\0' ||
      CITY_LAT < -90.0f || CITY_LAT > 90.0f ||
      CITY_LON < -180.0f || CITY_LON > 180.0f ||
      (CITY_LAT == 0.0f && CITY_LON == 0.0f)) {
    weatherUpdateAttempted = true;
    lastWeatherUpdate = millis();
    Serial.println(F("Weather setup incomplete; configure API key and location in the dashboard."));
    return;
  }

  Serial.println(F("Updating current weather..."));
  OpenWeatherMapCurrentData newCurrent;
  const bool currentOK = weatherClient.updateCurrent(
    &newCurrent, OWM_API_KEY, CITY_LAT, CITY_LON
  );

  openWeatherOnline = currentOK;

  if (currentOK) {
    currentWeather = newCurrent;
    currentWeatherValid = true;
    currentWeatherUpdatedAt = millis();
    Serial.printf("Current: %s, %.1f C, humidity %u%%\n",
                  currentWeather.cityName.c_str(),
                  currentWeather.temp,
                  currentWeather.humidity);
  } else {
    Serial.println(F("Current weather update failed; keeping last valid data."));
  }

  Serial.println(F("Updating forecast..."));
  OpenWeatherMapForecastData newForecasts[FORECAST_COUNT];
  const uint8_t allowedHours[] = {12};
  forecastClient.setAllowedHours(allowedHours, sizeof(allowedHours));
  const uint8_t received = forecastClient.updateForecasts(
    newForecasts, OWM_API_KEY, CITY_LAT, CITY_LON, FORECAST_COUNT
  );

  if (received >= FORECAST_COUNT) {
    for (uint8_t i = 0; i < FORECAST_COUNT; i++) {
      forecasts[i] = newForecasts[i];
    }
    forecastItems = received;
    forecastValid = true;
    forecastUpdatedAt = millis();
    Serial.printf("Forecast records: %u\n", received);
  } else {
    Serial.printf("Forecast incomplete (%u); keeping last valid forecast.\n", received);
  }

  Serial.println(F("Updating 24-hour chart forecast..."));

  const uint8_t chartReceived = chartForecastClient.updateForecasts(
    chartForecasts,
    OWM_API_KEY,
    CITY_LAT,
    CITY_LON,
    CHART_POINTS
  );

  if (chartReceived >= CHART_POINTS) {
    chartForecastItems = chartReceived;
    chartForecastValid = true;
    chartForecastUpdatedAt = millis();
    Serial.printf("Chart forecast records: %u\n", chartReceived);
  } else {
    Serial.printf(
      "Chart forecast incomplete (%u); keeping last valid chart.\n",
      chartReceived
    );
  }

  lastWeatherUpdate = millis();
  weatherUpdateAttempted = true;
  drawScreen();
}

void drawCityName() {
  if (!currentWeatherValid) return;

  oled.setFont(u8g2_font_5x8_tf);

  char cityText[28];
  snprintf(cityText, sizeof(cityText), "CITY: %.20s",
           currentWeather.cityName.c_str());

  const int16_t x = (128 - oled.getStrWidth(cityText)) / 2;
  oled.drawStr(x, 8, cityText);
}

void drawHeader() {
  oled.setFont(u8g2_font_5x8_tf);

  if (currentWeatherValid) {

    String city = weatherSettings.city;
    if (city.length() > 20) city.remove(20);

    const int16_t x = (128 - oled.getStrWidth(city.c_str())) / 2;
    oled.drawStr(x, 8, city.c_str());
  }

  oled.drawHLine(0, 11, 128);
}

void drawScreen() {
  oled.clearBuffer();
  drawHeader();

  if (activePage == 0) {
    drawDateTimePage();
  }
  else if (activePage == 1) {
    drawCurrentWeatherPage();
  }
  else if (activePage == 2) {
    drawForecastPage();
  }
  else {
    drawTemperatureChartPage();
  }

  drawPageIndicators();
  drawFooter();
  oled.sendBuffer();
}

void drawDateTimePage() {
  time_t now = time(nullptr);
  struct tm timeInfo;

  oled.setFont(u8g2_font_6x12_tf);

  if (now > 100000) {
    localtime_r(&now, &timeInfo);

    char dateText[24];
    snprintf(dateText, sizeof(dateText), "%s  %02d/%02d/%04d",
             WEEKDAYS[timeInfo.tm_wday],
             timeInfo.tm_mday,
             timeInfo.tm_mon + 1,
             timeInfo.tm_year + 1900);

    oled.drawStr(64 - oled.getStrWidth(dateText) / 2, 22, dateText);

    char timeText[12];
    snprintf(timeText, sizeof(timeText), "%02d:%02d:%02d",
             timeInfo.tm_hour, timeInfo.tm_min, timeInfo.tm_sec);

    oled.setFont(u8g2_font_logisoso20_tn);
    oled.drawStr(64 - oled.getStrWidth(timeText) / 2, 48, timeText);
  } else {
    oled.drawStr(37, 21, "LOCAL TIME");
    oled.setFont(u8g2_font_helvB14_tf);
    oled.drawStr(27, 43, "Syncing NTP");
  }

  const int16_t iconX = 119;
  const int16_t iconY = 48;

  if (openWeatherOnline) {
    oled.drawDisc(iconX, iconY, 3, U8G2_DRAW_ALL);
  } else {
    oled.drawCircle(iconX, iconY, 3);
  }
}

void drawCurrentWeatherPage() {
  
  oled.setFont(u8g2_font_5x8_tf);
  oled.drawStr(1, 21, "OUT");
  oled.drawStr(115, 21, "IN");

  oled.drawVLine(64, 15, 35);

  if (currentWeatherValid) {
    drawWeatherIcon(3, 21, currentWeather.icon, 22);
  }

  char outdoorTemp[12];

  if (currentWeatherValid) {
    snprintf(outdoorTemp, sizeof(outdoorTemp),
         "%.0f", currentWeather.temp);
  } else {
    snprintf(outdoorTemp, sizeof(outdoorTemp), "--.-");
  }

  oled.setFont(u8g2_font_logisoso18_tn);
  oled.drawStr(33, 42, outdoorTemp);

  char indoorTemp[12];

  if (indoorDataValid) {
    snprintf(indoorTemp, sizeof(indoorTemp),
            "%.1f", indoorTemperature);
  } else {
    snprintf(indoorTemp, sizeof(indoorTemp), "--.-");
  }

  oled.setFont(u8g2_font_logisoso18_tn);
  oled.drawStr(76, 42, indoorTemp);

  oled.setFont(u8g2_font_5x8_tf);

  char outdoorHumidity[14];
  char indoorHumidityText[14];

  if (currentWeatherValid) {
    snprintf(outdoorHumidity, sizeof(outdoorHumidity),
             "%u%%", currentWeather.humidity);
  } else {
    snprintf(outdoorHumidity, sizeof(outdoorHumidity),
             "--%%");
  }

  if (indoorDataValid) {
    snprintf(indoorHumidityText, sizeof(indoorHumidityText),
             "%.0f%%", indoorHumidity);
  } else {
    snprintf(indoorHumidityText, sizeof(indoorHumidityText),
             "--%%");
  }

  oled.drawStr(42, 21, outdoorHumidity);
  oled.drawStr(73, 21, indoorHumidityText);
}

void drawForecastPage() {
  if (!forecastValid || forecastItems < FORECAST_COUNT) {
    oled.setFont(u8g2_font_6x12_tf);
    oled.drawStr(25, 29, "FORECAST");
    oled.drawStr(15, 44, "Forecast unavailable");
    return;
  }

  for (uint8_t i = 0; i < FORECAST_COUNT; i++) {
    const int16_t centerX = 22 + (i * 42);

    time_t forecastTime = forecasts[i].observationTime;
    struct tm forecastInfo;
    localtime_r(&forecastTime, &forecastInfo);

    oled.setFont(u8g2_font_5x8_tf);
    const char* day = WEEKDAYS[forecastInfo.tm_wday];

    oled.drawStr(
      centerX - oled.getStrWidth(day) / 2,
      23,
      day
    );

    drawWeatherIcon(centerX - 10, 23, forecasts[i].icon, 18);

    char tempText[12];
    snprintf(tempText, sizeof(tempText), "%.0fC", forecasts[i].temp);

    oled.setFont(u8g2_font_6x10_tf);
    oled.drawStr(
      centerX - oled.getStrWidth(tempText) / 2,
      50,
      tempText
    );
  }
}

void drawTemperatureChartPage() {
  oled.setFont(u8g2_font_5x8_tf);

  if (!chartForecastValid || chartForecastItems < CHART_POINTS) {
    oled.drawStr(15, 29, "24H TEMP FORECAST");
    oled.drawStr(17, 44, "Chart unavailable");
    return;
  }

  float minTemp = chartForecasts[0].temp;
  float maxTemp = chartForecasts[0].temp;

  for (uint8_t i = 1; i < CHART_POINTS; i++) {
    if (chartForecasts[i].temp < minTemp)
      minTemp = chartForecasts[i].temp;

    if (chartForecasts[i].temp > maxTemp)
      maxTemp = chartForecasts[i].temp;
  }

  const char* title = "24H TEMPERATURE FORECAST";
  oled.drawStr(
    (128 - oled.getStrWidth(title)) / 2,
    20,
    title
  );

  char rangeText[24];
  snprintf(rangeText, sizeof(rangeText), "%.0fC - %.0fC",
           minTemp, maxTemp);

  oled.drawStr(
    (128 - oled.getStrWidth(rangeText)) / 2,
    28,
    rangeText
  );

  const int16_t graphLeft = 8;
  const int16_t graphTop = 31;
  const int16_t graphBottom = 43;
  const int16_t graphWidth = 112;

  float range = maxTemp - minTemp;
  if (range < 1.0f) range = 1.0f;

  int16_t previousX = 0;
  int16_t previousY = 0;

  for (uint8_t i = 0; i < CHART_POINTS; i++) {
    const int16_t x = graphLeft +
      (int32_t)i * graphWidth / (CHART_POINTS - 1);

    const int16_t y = graphBottom -
      (int16_t)((chartForecasts[i].temp - minTemp) *
      (graphBottom - graphTop) / range);

    if (i > 0) {
      oled.drawLine(previousX, previousY, x, y);
    }

    oled.drawDisc(x, y, 2, U8G2_DRAW_ALL);

    previousX = x;
    previousY = y;
  }

  oled.drawStr(8, 52, "NOW");
  oled.drawStr(57, 52, "12H");
  oled.drawStr(105, 52, "21H");
}

void drawPageIndicators() {
  uint8_t enabledCount = 0;

  for (uint8_t i = 0; i < 4; i++) {
    if (pageSettings.enabled[pageSettings.order[i]]) {
      enabledCount++;
    }
  }

  if (enabledCount == 0) return;

  const int16_t spacing = 7;
  const int16_t startX = 64 - ((enabledCount - 1) * spacing) / 2;

  uint8_t index = 0;

  for (uint8_t i = 0; i < 4; i++) {
    uint8_t page = pageSettings.order[i];

    if (!pageSettings.enabled[page]) continue;

    const int16_t x = startX + index * spacing;

    if (page == activePage) {
      oled.drawDisc(x, 60, 2, U8G2_DRAW_ALL);
    } else {
      oled.drawCircle(x, 60, 2, U8G2_DRAW_ALL);
    }

    index++;
  }
}

void drawFooter() {
  oled.drawHLine(0, 53, 128);
  oled.setFont(u8g2_font_5x8_tf);

  time_t now = time(nullptr);
  if (now > 100000) {
    struct tm timeInfo;
    localtime_r(&now, &timeInfo);
    char clockText[8];
    snprintf(clockText, sizeof(clockText), "%02d:%02d", timeInfo.tm_hour, timeInfo.tm_min);
    oled.drawStr(0, 63, clockText);
  } else {
    oled.drawStr(0, 63, "--:--");
  }

  if (currentWeatherValid) {
    char tempText[12];
    snprintf(tempText, sizeof(tempText), "%.1fC", currentWeather.temp);
    oled.drawStr(128 - oled.getStrWidth(tempText), 63, tempText);
  } else {
    oled.drawStr(105, 63, "--.-C");
  }
}

void drawWeatherIcon(int16_t x, int16_t y, const String& iconCode, uint8_t size) {
  if (iconCode.startsWith("01")) {
    if (iconCode.endsWith("n")) {
      drawMoon(x, y, size);
    } else {
      drawSun(x, y, size);
    }
  }
  else if (iconCode.startsWith("02")) {
    if (iconCode.endsWith("n")) {
      drawMoon(x, y, size * 3 / 4);
      drawCloudShape(x + size / 4, y + size / 3, size * 3 / 4);
    } else {
      drawSun(x, y, size);
      drawCloudShape(x + size / 4, y + size / 3, size * 3 / 4);
    }
  }
  else if (iconCode.startsWith("03")) {
    drawCloudShape(x, y, size);
  }
  else if (iconCode.startsWith("04")) {
    drawOvercast(x, y, size);
  }
  else if (iconCode.startsWith("09")) {
    drawShowers(x, y, size);
  }
  else if (iconCode.startsWith("10")) {
    drawRain(x, y, size);
  }
  else if (iconCode.startsWith("11")) {
    drawThunder(x, y, size);
  }
  else if (iconCode.startsWith("13")) {
    drawSnow(x, y, size);
  }
  else {
    drawFog(x, y, size);
  }
}

void drawSun(int16_t x, int16_t y, uint8_t size) {
  int16_t cx = x + size / 2;
  int16_t cy = y + size / 2;
  int16_t radius = size / 5;

  oled.drawDisc(cx, cy, radius);

  for (uint8_t a = 0; a < 8; a++) {
    float angle = a * 0.785398f;

    int16_t x1 = cx + cos(angle) * (radius + 3);
    int16_t y1 = cy + sin(angle) * (radius + 3);

    int16_t x2 = cx + cos(angle) * (radius + size / 5);
    int16_t y2 = cy + sin(angle) * (radius + size / 5);

    oled.drawLine(x1, y1, x2, y2);
  }
}

void drawMoon(int16_t x, int16_t y, uint8_t size) {
  int16_t cx = x + size / 2;
  int16_t cy = y + size / 2;
  int16_t radius = size * 36 / 100;

  oled.setDrawColor(1);
  oled.drawDisc(cx, cy, radius);

  oled.setDrawColor(0);
  oled.drawDisc(
    cx + size / 5,
    cy - size / 10,
    radius
  );

  oled.setDrawColor(1);
}

void drawCloudShape(int16_t x, int16_t y, uint8_t size) {

  static const uint8_t cloudX[] = {
    12, 8, 6, 5, 5, 7, 10, 14, 19, 24,
    29, 31, 33, 36, 40, 45, 50, 55, 60, 64,
    67, 69, 73, 78, 83, 88, 92, 95, 96, 95,
    93, 90, 86, 82
  };
  static const uint8_t cloudY[] = {
    72, 69, 65, 60, 54, 48, 42, 38, 35, 34,
    35, 30, 25, 21, 18, 16, 16, 17, 20, 24,
    29, 34, 32, 32, 34, 38, 43, 49, 55, 60,
    65, 69, 71, 72
  };
  const uint8_t count = sizeof(cloudX) / sizeof(cloudX[0]);

  for (uint8_t i = 0; i < count; i++) {
    const uint8_t next = (i + 1) % count;
    const int16_t x1 = x + (int16_t)size * cloudX[i] / 100;
    const int16_t y1 = y + (int16_t)size * cloudY[i] / 100;
    const int16_t x2 = x + (int16_t)size * cloudX[next] / 100;
    const int16_t y2 = y + (int16_t)size * cloudY[next] / 100;
    oled.drawLine(x1, y1, x2, y2);
  }
}

void drawOvercast(int16_t x, int16_t y, uint8_t size) {
  uint8_t cloudSize = size * 3 / 4;

  int16_t backX = x + size / 6;
  int16_t backY = y;
  drawCloudShape(backX, backY, cloudSize);

  oled.setDrawColor(0);
  oled.drawBox(
    x + size / 8,
    y + cloudSize * 55 / 100,
    cloudSize - size / 8,
    cloudSize * 45 / 100
  );

  oled.setDrawColor(1);
  drawCloudShape(
    x,
    y + size / 4,
    cloudSize
  );
}

void drawCloud(int16_t x, int16_t y, uint8_t size) {
  drawCloudShape(x, y, size);
}

void drawRain(int16_t x, int16_t y, uint8_t size) {
  uint8_t cloudSize = size * 3 / 4;
  drawCloudShape(x, y, cloudSize);

  uint8_t r = size / 12;
  if (r < 2) r = 2;

  int16_t rainY = y + cloudSize * 72 / 100 + 3;

  drawHollowRaindrop(x + cloudSize / 4, rainY, r);
  drawHollowRaindrop(x + cloudSize / 2, rainY, r);
  drawHollowRaindrop(x + cloudSize * 3 / 4, rainY, r);
}

void drawShowers(int16_t x, int16_t y, uint8_t size) {
  uint8_t cloudSize = size * 3 / 4;
  drawCloudShape(x, y, cloudSize);

  uint8_t r = size / 14;
  if (r < 2) r = 2;

  int16_t rainY = y + cloudSize * 72 / 100 + 2;

  drawHollowRaindrop(x + cloudSize / 5, rainY, r);
  drawHollowRaindrop(x + cloudSize * 2 / 5, rainY + 2, r);
  drawHollowRaindrop(x + cloudSize * 3 / 5, rainY, r);
  drawHollowRaindrop(x + cloudSize * 4 / 5, rainY + 2, r);

  drawHollowRaindrop(x + cloudSize * 35 / 100, rainY + r * 4, r);
  drawHollowRaindrop(x + cloudSize * 65 / 100, rainY + r * 4, r);
}

void drawHollowRaindrop(int16_t x, int16_t y, uint8_t r) {
  oled.drawLine(x, y, x - r, y + r * 2);
  oled.drawLine(x, y, x + r, y + r * 2);
  oled.drawCircle(x, y + r * 2, r);
}

void drawSnow(int16_t x, int16_t y, uint8_t size) {
  uint8_t cloudSize = size * 3 / 4;

  drawCloudShape(x, y, cloudSize);

  int16_t cx1 = x + cloudSize / 4;
  int16_t cx2 = x + cloudSize / 2;
  int16_t cx3 = x + cloudSize * 3 / 4;

  int16_t snowY = y + cloudSize * 72 / 100 + 4;

  uint8_t r = size / 12;
  if (r < 2) r = 2;

  oled.drawDisc(cx1, snowY, r);
  oled.drawDisc(cx2, snowY + 2, r);
  oled.drawDisc(cx3, snowY, r);

  oled.drawDisc(x + cloudSize * 35 / 100, snowY + r * 3, r);
  oled.drawDisc(x + cloudSize * 65 / 100, snowY + r * 3, r);
}

void drawThunder(int16_t x, int16_t y, uint8_t size) {
  drawCloudShape(x, y, size * 3 / 4);
  const int16_t bx = x + size / 2;
  const int16_t by = y + size * 3 / 4;
  oled.drawLine(bx, by, bx - size / 8, by + size / 5);
  oled.drawLine(bx - size / 8, by + size / 5, bx + size / 12, by + size / 5);
  oled.drawLine(bx + size / 12, by + size / 5, bx - size / 12, by + size / 3);
}

void drawFog(int16_t x, int16_t y, uint8_t size) {

  y += 4;
  const int16_t w = size;
  const int16_t h = size;

  static const int8_t cloud[][2] = {
    {18, 59}, {12, 57}, {8, 53}, {6, 48},
    {6, 43}, {8, 37}, {12, 33}, {18, 31},
    {20, 23}, {24, 16}, {31, 10}, {40, 7},
    {50, 7}, {59, 10}, {66, 17}, {70, 25},
    {76, 24}, {83, 26}, {89, 31}, {93, 38},
    {95, 46}, {93, 53}, {89, 58}, {83, 60}
  };

  for (uint8_t i = 0; i < 23; i++) {
    oled.drawLine(
      x + cloud[i][0] * w / 100,
      y + cloud[i][1] * h / 100,
      x + cloud[i + 1][0] * w / 100,
      y + cloud[i + 1][1] * h / 100
    );
  }

  static const int8_t innerWave[][2] = {
    {24, 58}, {31, 54}, {40, 53},
    {49, 56}, {57, 59}, {65, 58},
    {72, 55}
  };

  for (uint8_t i = 0; i < 6; i++) {
    oled.drawLine(
      x + innerWave[i][0] * w / 100,
      y + innerWave[i][1] * h / 100,
      x + innerWave[i + 1][0] * w / 100,
      y + innerWave[i + 1][1] * h / 100
    );
  }

  static const int8_t middleWave[][2] = {
    {10, 72}, {22, 75}, {34, 72},
    {46, 69}, {58, 72}, {70, 75},
    {82, 72}, {91, 73}
  };

  for (uint8_t i = 0; i < 7; i++) {
    oled.drawLine(
      x + middleWave[i][0] * w / 100,
      y + middleWave[i][1] * h / 100,
      x + middleWave[i + 1][0] * w / 100,
      y + middleWave[i + 1][1] * h / 100
    );
  }

  static const int8_t bottomWave[][2] = {
    {27, 88}, {38, 85}, {50, 87},
    {62, 90}, {73, 87}
  };

  for (uint8_t i = 0; i < 4; i++) {
    oled.drawLine(
      x + bottomWave[i][0] * w / 100,
      y + bottomWave[i][1] * h / 100,
      x + bottomWave[i + 1][0] * w / 100,
      y + bottomWave[i + 1][1] * h / 100
    );
  }
}

#include "ViraMedar_Weather.h"

ViraMedar_Weather::ViraMedar_Weather() : begun_(false) {}

void ViraMedar_Weather::setI2CPins(uint8_t sdaPin, uint8_t sclPin) {
  if (!begun_) {
    WEATHER_I2C_SDA_PIN = sdaPin;
    WEATHER_I2C_SCL_PIN = sclPin;
  }
}

void ViraMedar_Weather::setOLEDAddress(uint8_t address) {
  if (!begun_ && (address == 0x3C || address == 0x3D)) {
    WEATHER_OLED_ADDRESS = address;
  }
}

void ViraMedar_Weather::setSHT31Address(uint8_t address) {
  if (!begun_ && (address == 0x44 || address == 0x45)) {
    WEATHER_SHT31_ADDRESS = address;
  }
}

void ViraMedar_Weather::setTimeZone(long gmtOffsetSeconds, int daylightOffsetSeconds) {
  if (!begun_) {
    GMT_OFFSET_SECONDS = gmtOffsetSeconds;
    DAYLIGHT_OFFSET_SECONDS = daylightOffsetSeconds;
  }
}

void ViraMedar_Weather::setWeatherUpdateInterval(uint32_t intervalMs) {
  if (!begun_ && intervalMs >= 60000UL) {
    WEATHER_UPDATE_INTERVAL = intervalMs;
  }
}

void ViraMedar_Weather::setWebExtension(const ViraWeatherWebExtension& extension) {
  customWebHtml = extension.html ? String(extension.html) : String();
  customWebCss = extension.css ? String(extension.css) : String();
  customWebJs = extension.js ? String(extension.js) : String();
}

bool ViraMedar_Weather::begin() {
  if (begun_) return true;
  weatherBeginInternal();
  begun_ = true;
  return true;
}

void ViraMedar_Weather::update() {
  if (begun_) weatherUpdateInternal();
}
