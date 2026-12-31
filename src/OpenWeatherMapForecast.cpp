/**The MIT License (MIT)
 
 Copyright (c) 2018 by ThingPulse Ltd., https://thingpulse.com
 
 Permission is hereby granted, free of charge, to any person obtaining a copy
 of this software and associated documentation files (the "Software"), to deal
 in the Software without restriction, including without limitation the rights
 to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 copies of the Software, and to permit persons to whom the Software is
 furnished to do so, subject to the following conditions:
 
 The above copyright notice and this permission notice shall be included in all
 copies or substantial portions of the Software.
 
 THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 SOFTWARE.
 */

#include <ESPWiFi.h>
#include <WiFiClient.h>
#include "OpenWeatherMapForecast.h"

OpenWeatherMapForecast::OpenWeatherMapForecast() {

}

uint8_t OpenWeatherMapForecast::updateForecasts(OpenWeatherMapForecastData *data, String appId, String location, uint8_t maxForecasts) {
  this->maxForecasts = maxForecasts;
  return doUpdate(data, buildPath(appId, "q=" + location));
}

uint8_t OpenWeatherMapForecast::updateForecasts(OpenWeatherMapForecastData *data, String appId, float lat, float lon, uint8_t maxForecasts) {
  this->maxForecasts = maxForecasts;
  return doUpdate(data, buildPath(appId, "lat=" + String(lat) + "&lon=" + String(lon)));
}

uint8_t OpenWeatherMapForecast::updateForecastsById(OpenWeatherMapForecastData *data, String appId, String locationId, uint8_t maxForecasts) {
  this->maxForecasts = maxForecasts;
  return doUpdate(data, buildPath(appId, "id=" + locationId));
}

String OpenWeatherMapForecast::buildPath(String appId, String locationParameter) {
  String units = metric ? "metric" : "imperial";
  return "/data/2.5/forecast?" + locationParameter + "&appid=" + appId + "&units=" + units + "&lang=" + language;
}

uint8_t OpenWeatherMapForecast::doUpdate(OpenWeatherMapForecastData *data, String path) {
  const unsigned long timeoutMs = 10000UL;
  unsigned long lastActivity = millis();
  this->weatherItemCounter = 0;
  this->currentForecast = 0;
  this->data = data;
  JsonStreamingParser parser;
  parser.setListener(this);
  Serial.printf("[HTTP] Requesting resource at http://%s:%u%s\n", host.c_str(), port, path.c_str());

  WiFiClient client;
  bool connected = false;
#if defined(ESP8266)
  connected = client.connect(host, port);
#else
  connected = client.connect(host.c_str(), port);
#endif

  if (!connected) {
    Serial.println("[HTTP] failed to connect to host");
    this->data = nullptr;
    return 0;
  }

  client.print("GET " + path + " HTTP/1.1\r\n"
               "Host: " + host + "\r\n"
               "Connection: close\r\n\r\n");

  bool isBody = false;
  while (client.connected() || client.available()) {
    if (client.available()) {
      char c = static_cast<char>(client.read());
      lastActivity = millis();
      if (c == '{' || c == '[') isBody = true;
      if (isBody) parser.parse(c);
    } else {
      if (millis() - lastActivity > timeoutMs) {
        Serial.println("[HTTP] forecast response timeout; preserving existing display data");
        client.stop();
        break;
      }
      yield();
    }
  }

  client.stop();
  this->data = nullptr;
  return currentForecast;
}

void OpenWeatherMapForecast::whitespace(char c) {
  Serial.println("whitespace");
}

void OpenWeatherMapForecast::startDocument() {
  Serial.println("start document");
}

void OpenWeatherMapForecast::key(String key) {
  currentKey = String(key);
}

void OpenWeatherMapForecast::value(String value) {
  if (currentForecast >= maxForecasts) {
    return;
  }
  
  if (currentKey == "dt") {
    data[currentForecast].observationTime = value.toInt();

    if (allowedHoursCount > 0) {
      time_t time = data[currentForecast].observationTime;
      struct tm* timeInfo;
      timeInfo = gmtime(&time);
      uint8_t currentHour = timeInfo->tm_hour;
      for (uint8_t i = 0; i < allowedHoursCount; i++) {
        if (currentHour == allowedHours[i]) {
          isCurrentForecastAllowed = true;
          return;
        }
      }
      isCurrentForecastAllowed = false;
      return;
    }
  }
  if (!isCurrentForecastAllowed) {
    return;
  }

  if (currentKey == "temp") {
    data[currentForecast].temp = value.toFloat();
    
    data[currentForecast].rain = 0;;
  }
  
  if (currentKey == "feels_like") {
    data[currentForecast].feelsLike = value.toFloat();
  }
  
  if (currentKey == "temp_min") {
    data[currentForecast].tempMin = value.toFloat();
  }
  
  if (currentKey == "temp_max") {
    data[currentForecast].tempMax = value.toFloat();
  }
  
  if (currentKey == "pressure") {
    data[currentForecast].pressure = value.toFloat();
  }
  
  if (currentKey == "sea_level") {
    data[currentForecast].pressureSeaLevel = value.toFloat();
  }
  
  if (currentKey == "grnd_level") {
    data[currentForecast].pressureGroundLevel = value.toFloat();
  }
  
  if (currentKey == "humidity") {
    data[currentForecast].humidity = value.toInt();
  }

  if (currentParent == "weather") {
    
    if (currentKey == "id") {
      data[currentForecast].weatherId = value.toInt();
    }

    if (currentKey == "main") {
      data[currentForecast].main = value;
    }
    
    if (currentKey == "description") {
      data[currentForecast].description = value;
    }
    
    if (currentKey == "icon") {
      data[currentForecast].icon = value;
      data[currentForecast].iconMeteoCon = getMeteoconIcon(value);
    }
  }
  
  if (currentKey == "all") {
    data[currentForecast].clouds = value.toInt();
  }

  if (currentKey == "speed") {
    data[currentForecast].windSpeed = value.toFloat();
  }
  
  if (currentKey == "deg") {
    data[currentForecast].windDeg = value.toFloat();
  }
  
  if (currentKey == "3h") {
    data[currentForecast].rain = value.toFloat();
  }

  if (currentKey == "dt_txt") {
    data[currentForecast].observationTimeText = value;
    
    currentForecast++;
  }
}

void OpenWeatherMapForecast::endArray() {

}

void OpenWeatherMapForecast::startObject() {
  currentParent = currentKey;
}

void OpenWeatherMapForecast::endObject() {
  if (currentParent == "weather") {
    weatherItemCounter++;
  }
  currentParent = "";
}

void OpenWeatherMapForecast::endDocument() {

}

void OpenWeatherMapForecast::startArray() {

}

String OpenWeatherMapForecast::getMeteoconIcon(String icon) {

  if (icon == "01d") 	{
    return "B";
  }
  
  if (icon == "01n") 	{
    return "C";
  }

  if (icon == "02d") 	{
    return "H";
  }
  
  if (icon == "02n") 	{
    return "4";
  }

  if (icon == "03d") 	{
    return "N";
  }
  
  if (icon == "03n") 	{
    return "5";
  }

  if (icon == "04d") 	{
    return "Y";
  }
  
  if (icon == "04n") 	{
    return "%";
  }

  if (icon == "09d") 	{
    return "R";
  }
  
  if (icon == "09n") 	{
    return "8";
  }

  if (icon == "10d") 	{
    return "Q";
  }
  
  if (icon == "10n") 	{
    return "7";
  }

  if (icon == "11d") 	{
    return "P";
  }
  
  if (icon == "11n") 	{
    return "6";
  }

  if (icon == "13d") 	{
    return "W";
  }
  
  if (icon == "13n") 	{
    return "#";
  }

  if (icon == "50d") 	{
    return "M";
  }
  
  if (icon == "50n") 	{
    return "M";
  }
  
  return ")";

}
