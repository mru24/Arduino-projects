#include <esp_now.h>
#include <WiFi.h>

typedef struct struct_message {
  char text[32];
  int number;
} struct_message;

struct_message incomingData;

// ✅ Updated callback for new ESP-NOW API
void onDataRecv(const esp_now_recv_info *recv_info, const uint8_t *incomingDataRaw, int len) {
  memcpy(&incomingData, incomingDataRaw, sizeof(incomingData));

  // Get sender MAC from recv_info
  char macStr[18];
  snprintf(macStr, sizeof(macStr),
           "%02X:%02X:%02X:%02X:%02X:%02X",
           recv_info->src_addr[0], recv_info->src_addr[1], recv_info->src_addr[2],
           recv_info->src_addr[3], recv_info->src_addr[4], recv_info->src_addr[5]);

  Serial.print("Received from: ");
  Serial.println(macStr);
  Serial.print("Message: ");
  Serial.print(incomingData.text);
  Serial.print(" | Number: ");
  Serial.println(incomingData.number);
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("Booting...");
  
  WiFi.mode(WIFI_STA);

  // Print MAC address so you can use it in sender
  Serial.print("Receiver MAC Address: ");
  Serial.println(WiFi.macAddress());

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW Init Failed!");
    return;
  }

  // ✅ Updated callback signature
  esp_now_register_recv_cb(onDataRecv);

  Serial.println("ESP-NOW Receiver Ready!");
}

void loop() {
  delay(10);
}
