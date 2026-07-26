// Code to display the NWS latest observation from a station (URL is set to KILN in Wilmington, OH)
// Some code from https://github.com/AxisNimble/TheFlightWall_OSS used to connect to wifi
// Copyright (c) 2026 Todd Johnson
// MIT License, see LICENSE

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <secretstuff.h>


#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_ADDR 0x3C
#define SDA_PIN 25
#define SCL_PIN 26
#define ONE_MINUTE_IN_MS 60000
#define ONE_SECOND_IN_MS 1000
#define ONE_HALF_SECOND_IN_MS 500
#define TEN_MINUTES_IN_MS 600000
#define SERIAL_RATE 9600

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
// Change "kiln" in the URL to the NWS station you want to use
const char* endpoint = "https://api.weather.gov/stations/kiln/observations/latest";

// Set the display to a known state
void resetdisplay() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
}

void setup() {
  Serial.begin(SERIAL_RATE);
  Wire.begin(SDA_PIN, SCL_PIN);
  
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    // Write an error and loop forever if the display doesn't init
    Serial.println("Initialization of display failed.");
    for (;;);
  }

  resetdisplay();
  display.println(F("ToddBucks Builds"));
  display.println(F("Starting up"));
  display.println(F("Connecting to Wifi"));
  display.display();

  int wifiAttempts = 1;

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(ONE_HALF_SECOND_IN_MS);
    resetdisplay();
    String wifiMessage = "Connection attempts: " + String(wifiAttempts);
    wifiAttempts++;
    display.println(wifiMessage);
    display.display();
  }

  resetdisplay();
  display.println("Wifi connected");
  display.display();
  delay(ONE_SECOND_IN_MS);
}

void loop() {
  resetdisplay();
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin(endpoint);
    http.addHeader("Accept", "application/geo+json");
    // Change the User-Agent to something you like
    http.addHeader("User-Agent", "(CHANGEME)");
    int httpResponseCode = http.GET();
    if (httpResponseCode != 200) {
      Serial.println("Non-200 response code!");
    } else {
      String payload = http.getString();
      JsonDocument doc;
      deserializeJson(doc, payload);
      String currentWeather = doc["properties"]["textDescription"];
      String currentTemperature = doc["properties"]["temperature"]["value"];
      String currentTemperatureFormatted = currentTemperature + "C";
      display.println("Current conditions:");
      display.println(currentWeather);
      display.println("Temperature:");
      display.setTextSize(2);
      display.println(currentTemperatureFormatted);
      display.display();
    }
  } else {
    Serial.println("Wifi not connected");
  }
  delay(TEN_MINUTES_IN_MS);
}