#include <WiFi.h>
#include <esp_now.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <esp_arduino_version.h>

// LCD address and dimensions
LiquidCrystal_I2C lcd(0x27, 16, 2);

volatile bool emergencyReceived = false;

void OnDataRecv(const esp_now_recv_info_t *info,
                const uint8_t *incomingData,
                int len) {

  if (len > 0) {
    emergencyReceived = true;
  }
}

void setup() {

  Serial.begin(115200);

  // Initialize LCD
  Wire.begin(21, 22);

  lcd.init();
  lcd.backlight();

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("SMART EMERGENCY");

  lcd.setCursor(0, 1);
  lcd.print("SYSTEM READY");

  // Initialize ESP-NOW
  WiFi.mode(WIFI_STA);

  Serial.print("Receiver MAC: ");
  Serial.println(WiFi.macAddress());

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW INIT FAILED");

    lcd.clear();
    lcd.print("COMMUNICATION");
    lcd.setCursor(0, 1);
    lcd.print("ERROR");

    return;
  }

  esp_now_register_recv_cb(OnDataRecv);

  Serial.println("RECEIVER READY");
}

void loop() {

  if (emergencyReceived) {

    emergencyReceived = false;

    Serial.println("EMERGENCY MESSAGE RECEIVED!");

    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print("EMERGENCY ALERT");

    lcd.setCursor(0, 1);
    lcd.print("SOS RECEIVED!");

  }

  delay(100);
}
