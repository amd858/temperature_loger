#include <ESP8266WiFi.h>
#include <WiFiClient.h>
#include <ThingSpeak.h>
#include <OneWire.h>
#include <DallasTemperature.h>

#define ONE_WIRE_BUS D2  // Data pin of DS18B20

#include "secrets.h"  // defines ssid / password / thingSpeakApiKey
const char *ntpServerName = "pool.ntp.org";

const long gmtOffset_sec = 0;
const int daylightOffset_sec = 3600;

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);
WiFiClient client;

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);
  sensors.begin();
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    sensors.requestTemperatures();
    float temperatureC = sensors.getTempCByIndex(0);
    if (temperatureC != DEVICE_DISCONNECTED_C) {
      Serial.print("Temperature: ");
      Serial.print(temperatureC);
      Serial.println(" °C");

      ThingSpeak.begin(client);
      ThingSpeak.setField(1, temperatureC);
      int httpCode = ThingSpeak.writeFields(2532899, thingSpeakApiKey);
      if (httpCode == 200) {
        Serial.println("Data sent to ThingSpeak successfully.");
        Serial.print("Timestamp: ");
      } else {
        Serial.println("Error sending data to ThingSpeak.");
      }
    } else {
      Serial.println("Error: Unable to read temperature.");
    }
  } else {
    Serial.println("Error: WiFi not connected.");
  }
  delay(12000); // Wait for 5 seconds before taking the next reading
}