
#include <WiFi.h>
#include <WiFiClient.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <Wire.h>
#include <DHT.h>
#include "homepage.h"

#include "DFRobot_BloodOxygen_S.h"
#include "LIS2DW12Sensor.h"
#include "secrets.h"
#include "ThingSpeak.h"


#define LED 2
#define DHTPIN 4
#define DHTTYPE DHT11
#define SDA 21
#define SCL 22

#define ACCEL_ADDR 0x18

char ssid[]= "AHotspot";
char Pass[]= "Passwerd";

WiFiClient client;
WebServer server(80);

unsigned long int myChannelID = 1234567;
const char* myWriteKey = "YOUR_WRITE_API_KEY";

DHT dht(DHTPIN, DHTTYPE);
LIS2DW12Sensor accel(&Wire);
DFRobot_BloodOxygen_S_I2C MAX30102(&Wire, 0x57);

void writeRegister(uint8_t reg, uint8_t value)
{
  Wire.beginTransmission(ACCEL_ADDR);
  Wire.write(reg);
  Wire.write(value);
  Wire.endTransmission();
}

void readAccelerometer(int16_t &x, int16_t &y, int16_t &z)
{
  Wire.beginTransmission(ACCEL_ADDR);
  Wire.write(0x28);
  Wire.endTransmission(false);

  if (Wire.requestFrom((uint8_t)ACCEL_ADDR, (uint8_t)6) == 6)
  {
    uint8_t xl = Wire.read();
    uint8_t xh = Wire.read();
    uint8_t yl = Wire.read();
    uint8_t yh = Wire.read();
    uint8_t zl = Wire.read();
    uint8_t zh = Wire.read();

    x = (int16_t)((xh << 8) | xl);
    y = (int16_t)((yh << 8) | yl);
    z = (int16_t)((zh << 8) | zl);
  }
  else
  {
    Serial.println("Accelerometer reading failed!");
  }

}

void handleRoot() {

    String webpage = homePagePart1;
    webpage += homePagePart2;
    webpage += homePagePart3;

    server.send(200, "text/html", webpage);

}

void setup() {
  Serial.begin(115200);
  dht.begin();
  Wire.begin(SDA, SCL, 10000);

  Serial.printf("Sensors initializing.....\n");

  while (!MAX30102.begin())
  {
    Serial.println("Sens0344 initialization failed!\n");
    delay(1000);
  }

  Serial.println("Sen0344 initialized successfully!\n");

  MAX30102.sensorStartCollect();

  writeRegister(0x20, 0x94);
  delay(100);

  Serial.println("Accelerometer initialized\n"); 
  pinMode(LED, OUTPUT);
  WiFi.mode(WIFI_STA);
  ThingSpeak.begin(client);

 if (WiFi.status() != WL_CONNECTED)
  {
    Serial.printf("Connecting to WiFi...\n");
    WiFi.begin(ssid, Pass);
    while (WiFi.status() != WL_CONNECTED)
    {
      delay(500);
      Serial.print(".");
    }
    Serial.printf("\nConnected to WiFi!\n");
    digitalWrite(LED, HIGH);
  } 

  server.on("/", handleRoot);
  server.begin();


  Serial.println("Webserver started!");
  Serial.println(WiFi.localIP());
}

void loop() {
int16_t x = 0, y = 0, z = 0;

server.handleClient();

readAccelerometer(x, y, z);

float accelX = x * 0.000061;
float accelY = y * 0.000061;
float accelZ = z * 0.000061;
Serial.printf("Accelerometer Readings...\n");
Serial.printf("==============================================\n");
Serial.printf("X: %.3f g, Y: %.3f g, Z: %.3f g\n",
              accelX, accelY, accelZ);
Serial.printf("==============================================\n");

  Serial.printf("DHT11 Readings... \n");
  Serial.printf("==============================================\n");

  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();

  Serial.printf("Humidity: %.2f, Temperature: %.2f\n", humidity, temperature);
  Serial.printf("==============================================\n");

  MAX30102.getHeartbeatSPO2();

  Serial.printf("sen0344 Readings....\n");
  Serial.printf("==============================================\n");

  int BPM = MAX30102._sHeartbeatSPO2.Heartbeat;
  int SpO2 = MAX30102._sHeartbeatSPO2.SPO2;

  Serial.printf("BPM: %d per minute, SpO2: %d\n", BPM, SpO2);
  Serial.printf("==============================================\n");

  if (BPM > 0 && BPM <= 250 && SpO2 >= 70 && SpO2 <= 100) {
    ThingSpeak.setField(1, BPM);
    ThingSpeak.setField(2, SpO2);
  }
  
  ThingSpeak.setField(3, temperature);
  ThingSpeak.setField(4, humidity);
  
  int n = ThingSpeak.writeFields(TS_CHANNEL_ID, TS_WRITE_KEY);
  
  if(n == 200){
    Serial.println("Channel update successful.");
  }
  else{
    Serial.println("Problem updating channel. HTTP error code " + String(n));
  }
  delay(20000);
}