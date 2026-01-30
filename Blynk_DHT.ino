#define BLYNK_TEMPLATE_ID "TMPL34R8H875e"
#define BLYNK_TEMPLATE_NAME "Temp"
#define BLYNK_AUTH_TOKEN "djbT20N1TbVPEIxL4M2s990YvcRuQbOX"

#define BLYNK_PRINT Serial

#include <WiFi.h>            // For ESP32
//#include <ESP8266WiFi.h>   // Use this for ESP8266
#include <BlynkSimpleEsp32.h> // For ESP32
//#include <BlynkSimpleEsp8266.h> // For ESP8266

#include "DHT.h"

char ssid[] = "S";
char pass[] = "SMILE1234";

// DHT Settings
#define DHTPIN 4       // GPIO 4 (D2 on NodeMCU)
#define DHTTYPE DHT11  // Change to DHT22 if using DHT22

DHT dht(DHTPIN, DHTTYPE);

BlynkTimer timer;

// ⏱ Function to send sensor data to Blynk every 2 seconds
void sendSensor()
{
  float h = dht.readHumidity();
  float t = dht.readTemperature(); // Celsius

  if (isnan(h) || isnan(t)) {
    Serial.println("Failed to read from DHT sensor!");
    return;
  }

  Serial.print("Temp: ");
  Serial.print(t);
  Serial.print("°C   Humidity: ");
  Serial.println(h);

  Blynk.virtualWrite(V0, t); // Temperature
  Blynk.virtualWrite(V1, h); // Humidity
}

void setup()
{
  Serial.begin(9600);
  dht.begin();

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  timer.setInterval(2000L, sendSensor);  // Run every 2 seconds
}

void loop()
{
  Blynk.run();
  timer.run();
}
