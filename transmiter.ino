#include <esp_now.h>
#include <WiFi.h>
#include <esp_wifi.h>

// Receiver MAC Address
uint8_t receiverAddress[] = {
  0xB0, 0xCB, 0xD8, 0x07, 0x63, 0x74
};

// SOS button pin
#define SOS_BUTTON_PIN 4

// SOS message
uint8_t sosMessage = 1;

void setup() {

  Serial.begin(115200);

  pinMode(SOS_BUTTON_PIN, INPUT_PULLUP);

  // Start ESP32 Wi-Fi
  WiFi.mode(WIFI_STA);

  // Set communication channel
  esp_wifi_set_channel(1, WIFI_SECOND_CHAN_NONE);

  Serial.println("SMART EMERGENCY TRANSMITTER");

  // Initialize ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW initialization failed");
    return;
  }

  // Register receiver
  esp_now_peer_info_t peerInfo = {};

  memcpy(peerInfo.peer_addr, receiverAddress, 6);

  peerInfo.channel = 1;
  peerInfo.encrypt = false;
  peerInfo.ifidx = WIFI_IF_STA;

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Failed to add receiver");
    return;
  }

  Serial.println("RECEIVER CONNECTED SUCCESFULLY ");
}

void loop() {

  if (digitalRead(SOS_BUTTON_PIN) == LOW) {

    Serial.println("SOS BUTTON PRESSED!");

    esp_err_t result = esp_now_send(
      receiverAddress,
      &sosMessage,
      sizeof(sosMessage)
    );

    if (result == ESP_OK) {
      Serial.println("SOS MESSAGE SENT");
    } else {
      Serial.println("MESSAGE SEND FAILED");
    }

    delay(1000);
  }
}