#include <esp_now.h>
#include <WiFi.h>
#include <esp_wifi.h>

typedef struct struct_message {
  int id;
  float breath_rate;
  float heart_rate;
  float distance;
} struct_message;

struct_message incomingData;

void OnDataRecv(const esp_now_recv_info *info, const uint8_t *data, int len) {
  memcpy(&incomingData, data, sizeof(incomingData));

  Serial.print("From MAC: ");
  for (int i = 0; i < 6; i++) {
    if (info->src_addr[i] < 16) Serial.print("0");
    Serial.print(info->src_addr[i], HEX);
    if (i < 5) Serial.print(":");
  }
  Serial.println();

  Serial.print("ID = ");
  Serial.println(incomingData.id);

  Serial.print("breath_rate = ");
  Serial.println(incomingData.breath_rate);

  Serial.print("heart_rate = ");
  Serial.println(incomingData.heart_rate);

  Serial.print("distance = ");
  Serial.println(incomingData.distance);

  Serial.println("-----");
}

void setup() {
  Serial.begin(115200);
  delay(2000);

  WiFi.mode(WIFI_STA);
  WiFi.disconnect(true, true);
  delay(200);

  // チャネル固定
  esp_wifi_set_channel(1, WIFI_SECOND_CHAN_NONE);

  Serial.println("T-ETH-Lite ESP-NOW receiver start");
  Serial.print("Receiver MAC: ");
  Serial.println(WiFi.macAddress());
  Serial.println("Receiver channel fixed to 1");

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW init failed");
    return;
  }

  esp_now_register_recv_cb(OnDataRecv);
}

void loop() {
}