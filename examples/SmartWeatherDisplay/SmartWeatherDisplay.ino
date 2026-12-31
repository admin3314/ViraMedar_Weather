 // طراحی و برنامه‌نویسی: سید مصطفی میر موسوی | ViraMedar | @viramedar
#include <Arduino.h>
#include <Wire.h>
#include <ViraMedar_Weather.h>
#include "CustomWeb.h"

const uint8_t I2C_SDA_PIN = D2;
const uint8_t I2C_SCL_PIN = D1;

const uint8_t SHT31_I2C_ADDRESS = 0x44;

const uint8_t OLED_I2C_ADDRESS = 0x3C;

const uint32_t WEATHER_UPDATE_INTERVAL_MS = 20UL * 60UL * 1000UL;

const long GMT_OFFSET_SECONDS = 3L * 60L * 60L + 30L * 60L;
const int DAYLIGHT_OFFSET_SECONDS = 0;

ViraMedar_Weather weather;

void setup() {
  Serial.begin(115200);
  delay(100);

  Serial.println();
  Serial.println(F("Starting ViraMedar Weather 1.1.0..."));

  weather.setI2CPins(I2C_SDA_PIN, I2C_SCL_PIN);
  weather.setOLEDAddress(OLED_I2C_ADDRESS);
  weather.setSHT31Address(SHT31_I2C_ADDRESS);

  weather.setTimeZone(GMT_OFFSET_SECONDS, DAYLIGHT_OFFSET_SECONDS);
  weather.setWeatherUpdateInterval(WEATHER_UPDATE_INTERVAL_MS);

  weather.setWebExtension(VIRA_CUSTOM_WEB);

  weather.begin();
}

void loop() {
  weather.update();
}
