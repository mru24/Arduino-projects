#include <ESP8266WiFi.h>
#include <espnow.h>

uint8_t broadcastAddress[] = {0x48,0x55,0x19,0x12,0x49,0x27};

typedef struct struct_message {
  byte xAxisValue;
  byte yAxisValue;
  byte switchPress;
} struct_message;

struct_message data;

void OnDataRecv(uint8_t *mac, uint8_t *incomingData, uint8_t length) {
  if(length == 0) {
    return;
  }
  memcpy(&data, incomingData, sizeof(data));
  String inputData;
  inputData = inputData+"values "+data.xAxisValue+" "+data.yAxisValue+" "+data.switchPress;
  Serial.println(inputData);

}

void setup() {
  Serial.begin(115200);
  Serial.println();
  Serial.print("ESP Board MAC Address: ");
  Serial.println(WiFi.macAddress());
  // 48:55:19:12:49:27
  WiFi.mode(WIFI_STA);
  if(esp_now_init() != 0) {
    Serial.println("Error initiating ESP-NOW");
    return;
  }
  esp_now_set_self_role(ESP_NOW_ROLE_SLAVE);
  esp_now_register_recv_cb(OnDataRecv);
}

void loop() {

}
