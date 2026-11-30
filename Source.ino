#include <WiFi.h>
#include <WiFiClient.h>
#include <WebServer.h>
#include <ESPmDNS.h>


void setup() {
  Serial.begin(115200);
  while (!Serial) {
    delay(10);
  }

  Serial.println("ESP32 health monitor starting...");
}

void loop() {
  // Add your application code here
  delay(1000);
}
