#define BLYNK_TEMPLATE_ID "TMPL3H-HQeUeX"
#define BLYNK_TEMPLATE_NAME "led"
#define BLYNK_AUTH_TOKEN "ffQQtQ1EuJBu3qdtzHri6jIgQV3dyUUx"

// Comment this out to disable prints and save space
#define BLYNK_PRINT Serial

#include <WiFi.h>        // For ESP32
//#include <ESP8266WiFi.h> // Uncomment for ESP8266
#include <BlynkSimpleEsp32.h> // For ESP32
//#include <BlynkSimpleEsp8266.h> // Uncomment for ESP8266

char ssid[] = "S";
char pass[] = "SMILE1234";

int ledPin = 13;  // ESP32 GPIO2 or ESP8266 D4

// This function runs every time V0 changes from the app
BLYNK_WRITE(V0)
{
  int value = param.asInt();   // 0 or 1
  digitalWrite(ledPin, value);
}

void setup()
{
  Serial.begin(9600);
  pinMode(ledPin, OUTPUT);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
}

void loop()
{
  Blynk.run();
}
