#include <esp_now.h>
#include <WiFi.h>

// Replace this with your receiver’s MAC address
// 08:92:72:6D:4C:70
uint8_t receiverMac[] = {0x08, 0x92, 0x72, 0x6D, 0x4C, 0x70};

typedef struct struct_message {
  char text[32];
  int number;
} struct_message;

struct_message myData;

// ✅ Updated callback for new ESP-NOW API
void onDataSent(const wifi_tx_info_t *wifi_tx_info, esp_now_send_status_t status) {
  Serial.print("Send Status: ");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Success" : "Fail");
}

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);

  // Init ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW Init Failed!");
    return;
  }

  esp_now_register_send_cb(onDataSent);  // ✅ updated signature

  // Register peer
  esp_now_peer_info_t peerInfo = {};
  memcpy(peerInfo.peer_addr, receiverMac, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Failed to add peer");
    return;
  }

  Serial.println("ESP-NOW Sender Ready!");
}

void loop() {
  strcpy(myData.text, "Hello Receiver!");
  myData.number = random(0, 1000);

  esp_err_t result = esp_now_send(receiverMac, (uint8_t *)&myData, sizeof(myData));

  if (result == ESP_OK) {
    Serial.println("Message sent successfully");
  } else {
    Serial.println("Error sending the message");
  }

  delay(2000);
}
