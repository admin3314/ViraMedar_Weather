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
#include "OpenWeatherMapCurrent.h"

OpenWeatherMapCurrent::OpenWeatherMapCurrent() {

}

bool OpenWeatherMapCurrent::updateCurrent(OpenWeatherMapCurrentData *data, String appId, String location) {
  return doUpdate(data, buildPath(appId, "q=" + location));
}
bool OpenWeatherMapCurrent::updateCurrent(OpenWeatherMapCurrentData *data, String appId, float lat, float lon) {
  return doUpdate(data, buildPath(appId, "lat=" + String(lat) + "&lon=" + String(lon)));
}

bool OpenWeatherMapCurrent::updateCurrentById(OpenWeatherMapCurrentData *data, String appId, String locationId) {
  return doUpdate(data, buildPath(appId, "id=" + locationId));
}

String OpenWeatherMapCurrent::buildPath(String appId, String locationParameter) {
  String units = metric ? "metric" : "imperial";
  return "/data/2.5/weather?" + locationParameter + "&appid=" + appId + "&units=" + units + "&lang=" + language;
}

bool OpenWeatherMapCurrent::doUpdate(OpenWeatherMapCurrentData *data, String path) {
  const unsigned long timeoutMs = 10000UL;
  unsigned long lastActivity = millis();
  this->weatherItemCounter = 0;
  this->data = data;
  this->documentComplete = false;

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
    return false;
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
        Serial.println("[HTTP] response timeout; keeping previous weather data");
        client.stop();
        break;
      }
      yield();
    }
  }

  client.stop();
  this->data = nullptr;

  bool valid = documentComplete && data->cityName.length() > 0 && data->observationTime > 0;
  if (!valid) Serial.println("[HTTP] current weather response is incomplete or invalid");
  return valid;
}

void OpenWeatherMapCurrent::whitespace(char c) {
  Serial.println("whitespace");
}

void OpenWeatherMapCurrent::startDocument() {
  Serial.println("start document");
}

void OpenWeatherMapCurrent::key(String key) {
  currentKey = String(key);
}

void OpenWeatherMapCurrent::value(String value) {
  
  if (currentKey == "lon") {
    this->data->lon = value.toFloat();
  }
  
  if (currentKey == "lat") {
    this->data->lat = value.toFloat();
  }
  
  if (currentParent == "weather" && weatherItemCounter == 0) {
    
    if (currentKey == "id") {
      this->data->weatherId = value.toInt();
    }
    
    if (currentKey == "main") {
      this->data->main = value;
    }
    
    if (currentKey == "description") {
      this->data->description = value;
    }

    if (currentKey == "icon") {
      this->data->icon = value;
      this->data->iconMeteoCon = getMeteoconIcon(value);
    }

  }

  if (currentKey == "temp") {
    this->data->temp = value.toFloat();
  }
  
  if (currentKey == "feels_like") {
    this->data->feelsLike = value.toFloat();
  }
  
  if (currentKey == "pressure") {
    this->data->pressure = value.toInt();
  }
  
  if (currentKey == "humidity") {
    this->data->humidity = value.toInt();
  }
  
  if (currentKey == "temp_min") {
    this->data->tempMin = value.toFloat();
  }
  
  if (currentKey == "temp_max") {
    this->data->tempMax = value.toFloat();
  }
  
  if (currentKey == "visibility") {
    this->data->visibility = value.toInt();
  }
  
  if (currentKey == "speed") {
    this->data->windSpeed = value.toFloat();
  }
  
  if (currentKey == "deg") {
    this->data->windDeg = value.toFloat();
  }
  
  if (currentKey == "all") {
    this->data->clouds = value.toInt();
  }
  
  if (currentKey == "dt") {
    this->data->observationTime = value.toInt();
  }
  
  if (currentKey == "country") {
    this->data->country = value;
  }
  
  if (currentKey == "sunrise") {
    this->data->sunrise = value.toInt();
  }
  
  if (currentKey == "sunset") {
    this->data->sunset = value.toInt();
  }
  
  if (currentKey == "name") {
    this->data->cityName = value;
  }
}

void OpenWeatherMapCurrent::endArray() {

}

void OpenWeatherMapCurrent::startObject() {
  currentParent = currentKey;
}

void OpenWeatherMapCurrent::endObject() {
  if (currentParent == "weather") {
    weatherItemCounter++;
  }
  currentParent = "";
}

void OpenWeatherMapCurrent::endDocument() {
  documentComplete = true;
}

void OpenWeatherMapCurrent::startArray() {

}

String OpenWeatherMapCurrent::getMeteoconIcon(String icon) {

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
