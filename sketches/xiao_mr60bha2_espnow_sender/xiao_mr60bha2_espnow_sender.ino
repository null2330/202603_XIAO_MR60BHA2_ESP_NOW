#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include "Seeed_Arduino_mmWave.h"

#ifdef ESP32
#include <HardwareSerial.h>
HardwareSerial mmWaveSerial(0);
#else
#define mmWaveSerial Serial1
#endif

SEEED_MR60BHA2 mmWave;

typedef struct struct_message {
  int id;
  float breath_rate;
  float heart_rate;
  float distance;
} struct_message;

struct_message txData;

// T-ETH-Lite の MAC
uint8_t receiverMac[] = {0xA0, 0x85, 0xE3, 0xFD, 0x85, 0xD0};

void OnDataSent(const wifi_tx_info_t *info, esp_now_send_status_t status) {
  Serial.print("Send Status: ");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Success" : "Fail");
}

void setup() {
  Serial.begin(115200);
  delay(2000);

  Serial.println("XIAO MR60BHA2 + ESP-NOW sender start");

  mmWave.begin(&mmWaveSerial);
  Serial.println("mmWave begin OK");

  WiFi.mode(WIFI_STA);
  WiFi.disconnect(true, true);
  delay(200);

  // チャネル固定
  esp_wifi_set_channel(1, WIFI_SECOND_CHAN_NONE);

  Serial.print("XIAO STA MAC: ");
  Serial.println(WiFi.macAddress());
  Serial.println("Sender channel fixed to 1");

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW init failed");
    return;
  }

  esp_now_register_send_cb(OnDataSent);

  esp_now_peer_info_t peerInfo = {};
  memcpy(peerInfo.peer_addr, receiverMac, 6);
  peerInfo.channel = 1;
  peerInfo.encrypt = false;

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Failed to add peer");
    return;
  }

  Serial.println("Peer added OK");
}

void loop() {
  if (mmWave.update(100)) {
    bool hasBreath = false;
    bool hasHeart  = false;
    bool hasDist   = false;

    float breath_rate = -1.0;
    float heart_rate  = -1.0;
    float distance    = -1.0;

    if (mmWave.getBreathRate(breath_rate)) hasBreath = true;
    if (mmWave.getHeartRate(heart_rate))   hasHeart  = true;
    if (mmWave.getDistance(distance))      hasDist   = true;

    if (hasBreath || hasHeart || hasDist) {
      txData.id = 1;
      txData.breath_rate = breath_rate;
      txData.heart_rate  = heart_rate;
      txData.distance    = distance;

      Serial.print("Send -> breath_rate: ");
      Serial.print(txData.breath_rate);
      Serial.print(", heart_rate: ");
      Serial.print(txData.heart_rate);
      Serial.print(", distance: ");
      Serial.println(txData.distance);

      esp_err_t result = esp_now_send(receiverMac, (uint8_t *)&txData, sizeof(txData));
      if (result != ESP_OK) {
        Serial.print("esp_now_send() error = ");
        Serial.println(result);
      }
    }
  }

  delay(500);
}