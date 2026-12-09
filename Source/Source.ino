#include <WiFi.h>
#include <WiFiClient.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <Wire.h>


void setup() {
  Serial.begin(115200);
  Wire.begin(21,22, 10000);
  //SDL GPIO 21
  //SDA GPIO 22


}
void loop() {
 Wire.beginTransmission(0x57);
 Wire.Write(0x80);
 Wire.endTransmission();

 Wire.beginTransmission(0x18);
 Wire.Write(0x18);
 Wire.endTransmission()
  delay(1000);
}
