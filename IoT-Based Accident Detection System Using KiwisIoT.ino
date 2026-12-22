#include <ESP8266WiFi.h>
#include <SoftwareSerial.h>
#include <TinyGPSPlus.h>
#include <KiwisIoT.h>

// Wi-Fi Configuration
const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";
const char* topic = "YOUR_KIWISIOT_TOPIC_ID";

KiwisIoT kiwisiot(ssid, pass, topic);

// Sensor Pin Configuration
#define VIBRATION_PIN D7
#define BUZZER_PIN D2

// GPS Configuration
// GPS TX -> ESP8266 D5
// GPS RX -> ESP8266 D6
SoftwareSerial gpsSerial(D5, D6);

TinyGPSPlus gps;

// Timing Configuration
const unsigned long alertDuration = 5000;
const unsigned long sendInterval = 5000;
const unsigned long eventCooldown = 3000;

unsigned long alertStartTime = 0;
unsigned long lastSendTime = 0;
unsigned long lastEventTime = 0;

bool alertActive = false;
bool possibleImpact = false;

String vibrationStatus = "NORMAL";
String alertStatus = "NO EVENT";
String gpsLocation = "GPS NOT AVAILABLE";
String gpsStatus = "NO GPS FIX";

void setup() {

  Serial.begin(115200);

  gpsSerial.begin(9600);

  pinMode(VIBRATION_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(BUZZER_PIN, LOW);

  Serial.println("Smart Accident Detection System");

  kiwisiot.begin();
}

void loop() {

  kiwisiot.run();

  unsigned long currentTime = millis();

  // Read GPS Information
  while (gpsSerial.available()) {
    gps.encode(gpsSerial.read());
  }

  // Check GPS Fix
  if (gps.location.isValid()) {

    gpsStatus = "GPS FIX AVAILABLE";

    gpsLocation =
      String(gps.location.lat(), 6) + "," +
      String(gps.location.lng(), 6);

  } else {

    gpsStatus = "WAITING FOR GPS FIX";
    gpsLocation = "GPS NOT AVAILABLE";
  }

  // Read Vibration Sensor
  int vibration = digitalRead(VIBRATION_PIN);

  // Common SW-420 modules output LOW when vibration is detected.
  if (vibration == LOW &&
      currentTime - lastEventTime >= eventCooldown) {

    lastEventTime = currentTime;

    vibrationStatus = "VIBRATION DETECTED";
    alertStatus = "POSSIBLE IMPACT EVENT";

    possibleImpact = true;
    alertActive = true;

    alertStartTime = currentTime;

    digitalWrite(BUZZER_PIN, HIGH);

    Serial.println("Vibration Event Detected!");
    Serial.println("Possible Impact Event!");
  }

  // Stop Buzzer After Alert Duration
  if (alertActive &&
      currentTime - alertStartTime >= alertDuration) {

    digitalWrite(BUZZER_PIN, LOW);
    alertActive = false;
  }

  // Return to Normal Status After Event Cooldown
  if (possibleImpact &&
      !alertActive &&
      currentTime - lastEventTime >= eventCooldown) {

    possibleImpact = false;

    vibrationStatus = "NORMAL";
    alertStatus = "NO EVENT";
  }

  // Send Information to KiwisIoT
  if (currentTime - lastSendTime >= sendInterval) {

    lastSendTime = currentTime;

    Serial.print("Vibration Status: ");
    Serial.println(vibrationStatus);

    Serial.print("Alert Status: ");
    Serial.println(alertStatus);

    Serial.print("GPS Location: ");
    Serial.println(gpsLocation);

    Serial.print("GPS Status: ");
    Serial.println(gpsStatus);

    kiwisiot.send(0, vibrationStatus);
    kiwisiot.send(1, alertStatus);
    kiwisiot.send(2, gpsLocation);
    kiwisiot.send(3, gpsStatus);
  }
}