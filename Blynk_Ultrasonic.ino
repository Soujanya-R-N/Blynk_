#define BLYNK_TEMPLATE_ID "TMPL3-E6uKYr7"
#define BLYNK_TEMPLATE_NAME "Ultrasonic"
#define BLYNK_AUTH_TOKEN "Sl4iS8ixh7BJn9H3_gD7sPfr7lbD89v-"

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>  // For ESP32
// #include <BlynkSimpleEsp8266.h>  // Use this line instead if ESP8266

char auth[] = BLYNK_AUTH_TOKEN;
char ssid[] = "S";
char pass[] = "SMILE1234";

#define trigPin 5   // D5 for NodeMCU / GPIO5 ESP32
#define echoPin 7  // D6 for NodeMCU change to 18 for ESP32

long duration;
float distance_cm;

BlynkTimer timer;

// Function to measure and send data
void sendDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);
  distance_cm = (duration * 0.0343) / 2;

  Serial.print("Distance: ");
  Serial.print(distance_cm);
  Serial.println(" cm");

  Blynk.virtualWrite(V0, distance_cm);  // Send to Blynk App
}

void setup() {
  Serial.begin(9600);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  Blynk.begin(auth, ssid, pass);
  timer.setInterval(1000L, sendDistance); // send every 1 second
}

void loop() {
  Blynk.run();
  timer.run();
}
