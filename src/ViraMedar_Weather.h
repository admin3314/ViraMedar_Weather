#pragma once
// طراحی و برنامه‌نویسی: سید مصطفی میر موسوی | ViraMedar | @viramedar
#include <Arduino.h>

struct ViraWeatherWebExtension {
  const char* html;
  const char* css;
  const char* js;
};

class ViraMedar_Weather {
public:
  ViraMedar_Weather();

  void setI2CPins(uint8_t sdaPin, uint8_t sclPin);

  void setOLEDAddress(uint8_t address);

  void setSHT31Address(uint8_t address);

  void setTimeZone(long gmtOffsetSeconds, int daylightOffsetSeconds = 0);

  void setWeatherUpdateInterval(uint32_t intervalMs);

  void setWebExtension(const ViraWeatherWebExtension& extension);

  bool begin();

  void update();

private:
  bool begun_;
};
