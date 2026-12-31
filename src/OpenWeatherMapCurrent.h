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

#pragma once
#include <JsonListener.h>
#include <JsonStreamingParser.h>

typedef struct OpenWeatherMapCurrentData {
  
  float lon;
  
  float lat;
  
  uint16_t weatherId;
  
  String main;
  
  String description;
  
  String icon;
  String iconMeteoCon;
  
  float temp;
  
  float feelsLike;
  
  uint16_t pressure;
  
  uint8_t humidity;
  
  float tempMin;
  
  float tempMax;
  
  uint16_t visibility;
  
  float windSpeed;
  
  float windDeg;
  
  uint8_t clouds;
  
  uint32_t observationTime;
  
  String country;
  
  uint32_t sunrise;
  
  uint32_t sunset;
  
  String cityName;
} OpenWeatherMapCurrentData;

class OpenWeatherMapCurrent: public JsonListener {
  private:
    const String host = "api.openweathermap.org";
    const uint8_t port = 80;
    String currentKey;
    String currentParent;
    OpenWeatherMapCurrentData *data;
    uint8_t weatherItemCounter = 0;
    boolean metric = true;
    String language;
    bool documentComplete = false;

    bool doUpdate(OpenWeatherMapCurrentData *data, String path);
    String buildPath(String appId, String locationParameter);

  public:
    OpenWeatherMapCurrent();
    
    bool updateCurrent(OpenWeatherMapCurrentData *data, String appId, String location);
    bool updateCurrent(OpenWeatherMapCurrentData *data, String appId, float lat, float lon);
    
    bool updateCurrentById(OpenWeatherMapCurrentData *data, String appId, String locationId);

    void setMetric(boolean metric) {this->metric = metric;}
    boolean isMetric() { return metric; }
    void setLanguage(String language) { this->language = language; }
    String getLanguage() { return language; }
    
    String getMeteoconIcon(String icon);
    virtual void whitespace(char c);

    virtual void startDocument();

    virtual void key(String key);

    virtual void value(String value);

    virtual void endArray();

    virtual void endObject();

    virtual void endDocument();

    virtual void startArray();

    virtual void startObject();
};
