#define BLYNK_TEMPLATE_NAME "Projectxxxx"
#define BLYNK_TEMPLATE_ID "TMPLxxxxxx"  
#define BLYNK_AUTH_TOKEN "rdTcjKrDVkdUYQF-DJzTBcyYZQyJRjio"

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <ESP32Servo.h>
#include "RTClib.h"  // For RTC
#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>

// === LCD and UART Definitions ===
#define RXD2 16
#define SDA_PIN 14
#define SCL_PIN 13

LiquidCrystal_I2C lcd(0x27, 16, 2);
RTC_DS3231 rtc;

String line1 = "";
String line2 = "";
bool isSecondLine = false;

// === Display override timing ===
unsigned long messageTimer = 0;
const unsigned long messageDuration = 3000; // 3 seconds
bool showingCustomMsg = false;

// === Servo and Button Definitions ===
#define SERVO_PIN 12
#define WIPER_BUTTON 4

Servo myServo;

// === Headlight Trigger Definitions ===
#define HEADLIGHT_SWITCH 19   // Toggle switch input
#define HEADLIGHT_TRIG   18   // Output trigger to NXP

// === WiFi Credentials ===
const char* ssid = "YourWiFiSSID";         // <-- Change this
const char* password = "YourWiFiPassword"; // <-- Change this

void setup() {
  // === UART and Wire Setup ===
  Serial.begin(115200);
  Serial2.begin(115200, SERIAL_8N1, RXD2, -1);
  Wire.begin(SDA_PIN, SCL_PIN);

  // === Blynk ===
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, password);

  // === Wait 5 seconds before LCD init ===
  delay(5000);  // Delay for LCD to begin after 5 seconds
  lcd.begin(16, 2);
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Waiting Data...");

  // === RTC Setup ===
  rtc.begin();
  rtc.adjust(DateTime(2025, 7, 26, 10, 38, 0)); // Uncomment once to set RTC

  // === Servo Setup ===
  pinMode(WIPER_BUTTON, INPUT_PULLUP);
  myServo.attach(SERVO_PIN, 500, 2400);
  myServo.write(90);

  // === Headlight Setup ===
  pinMode(HEADLIGHT_SWITCH, INPUT_PULLUP);  // Toggle switch input
  pinMode(HEADLIGHT_TRIG, OUTPUT);          // Output to NXP
  digitalWrite(HEADLIGHT_TRIG, LOW);        // Default LOW
}

void loop() {
  Blynk.run();  // Run Blynk tasks

  // === UART Data Reading ===
  while (Serial2.available()) {
    char c = Serial2.read();
    if (c == '\n') {
      isSecondLine = true;
    } else if (c == '%') {
      displayData();
      sendToBlynk();  // Send data after full packet
      line1 = "";
      line2 = "";
      isSecondLine = false;
    } else {
      if (!isSecondLine) line1 += c;
      else line2 += c;
    }
  }

  // === Wiper Control ===
  if (digitalRead(WIPER_BUTTON) == LOW) {
    myServo.write(0);
    delay(500);
    myServo.write(90);
    delay(500);

    lcd.setCursor(0, 0);
    lcd.print("Wiper is Sweeping");
    messageTimer = millis();
    showingCustomMsg = true;
  }

  // === Headlight Control using toggle switch ===
  bool switchState = digitalRead(HEADLIGHT_SWITCH) == LOW; // LOW = switch ON

  digitalWrite(HEADLIGHT_TRIG, switchState ? HIGH : LOW);

  if (switchState) {
    lcd.setCursor(0, 1);
    lcd.print("Headlight ON     ");
    messageTimer = millis();
    showingCustomMsg = true;
  }

  // === Restore UART Display after timeout ===
  if (showingCustomMsg && millis() - messageTimer >= messageDuration) {
    lcd.setCursor(0, 0);
    lcd.print("                "); // clear
    lcd.setCursor(0, 0);
    lcd.print(line1);

    lcd.setCursor(0, 1);
    lcd.print("                "); // clear
    lcd.setCursor(0, 1);
    lcd.print(line2);

    showingCustomMsg = false;
  }
}

void displayData() {
  if (showingCustomMsg) return; // Skip updating LCD if custom message is active

  lcd.clear();

  int speed = line1.toInt();
  DateTime now = rtc.now();

  lcd.setCursor(0, 0);
  if (speed == 149 || speed == 150) {
    lcd.print("Overspeed Alert");
  } else {
    char buf[17];
    sprintf(buf, "%02d:%02d:%02d SPD:%d", now.hour(), now.minute(), now.second(), speed);
    lcd.print(buf);
  }

  lcd.setCursor(0, 1);
  lcd.print(line2);
}

void sendToBlynk() {
  int speed = line1.toInt();
  bool wiperStatus = digitalRead(WIPER_BUTTON) == LOW;
  bool headlightStatus = digitalRead(HEADLIGHT_SWITCH) == LOW;

  DateTime now = rtc.now();
  char timeBuf[10];
  sprintf(timeBuf, "%02d:%02d:%02d", now.hour(), now.minute(), now.second());

  Blynk.virtualWrite(V0, speed);          // Speed
  Blynk.virtualWrite(V1, line2);          // Temp as String
  Blynk.virtualWrite(V2, wiperStatus);    // Wiper status
  Blynk.virtualWrite(V3, headlightStatus);// Headlight status
  Blynk.virtualWrite(V4, timeBuf);        // Time (HH:MM:SS)
}
