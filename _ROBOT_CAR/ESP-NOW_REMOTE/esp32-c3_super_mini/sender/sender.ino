#include <esp32_now.h>
#include <WiFi.h>
// #include <Wire.h>
// #include <Adafruit_GFX.h>
// #include <Adafruit_SSD1306.h>

#define X_AXIS_PIN 0
#define Y_AXIS_PIN 1
#define SWITCH_PIN 6
// ESP Board MAC Address: 48:55:19:12:49:27
uint8_t receiverAddress[] = {0x48,0x55,0x19,0x12,0x49,0x27};

typedef struct struct_message {
  byte xAxisValue;
  byte yAxisValue;
  byte limit1;
  byte limit2;
  byte switchPress;
} struct_message;

struct_message data;
esp_now_peer_info_t peerInfo;

int mapAdnAdjustJoystickValues(int value,bool reverse) {
  if(value >= 2200) {
    value = map(value,2200,4095,127,254);
  } else if(value <= 1800) {
    value = map(value,1800,0,127,0);
  } else {
    value = 127;
  }
  if(reverse) {
    value = 254 - value;
  }
  return value;
}

void OnDataSent(const wifi_tx_info_t *info, esp_now_send_status_t status) {
  Serial.print("Last Packet Send Status: ");
  if (status == ESP_NOW_SEND_SUCCESS) {
    Serial.println("Delivery Success");
  } else {
    Serial.println("Delivery Fail");
  }
}

void setup() {
  Serial.begin(115200);
  Serial.println("Serial OK");
  WiFi.mode(WIFI_STA);

  if(esp_now_init() != ESP_OK) {
    Serial.println("Error initiating ESP-NOW");
    return;
  }

  esp_now_register_send_cb(OnDataSent);

  memcpy(peerInfo.peer_addr, receiverAddress, 6);
  peerInfo.channel = 0;  
  peerInfo.encrypt = false;
   
  if (esp_now_add_peer(&peerInfo) != ESP_OK){
    Serial.println("Failed to add peer");
    return;
  }

  pinMode(SWITCH_PIN, INPUT_PULLUP);
}

void loop() {
  data.xAxisValue = mapAdnAdjustJoystickValues(analogRead(X_AXIS_PIN),false);
  data.yAxisValue = mapAdnAdjustJoystickValues(analogRead(Y_AXIS_PIN),false);
  // right
  data.limit1 = 118+20;
  // left
  data.limit2 = 100+20;
  data.switchPress = false;

  Serial.print(data.limit1);
  Serial.print(" ");
  Serial.println(data.limit2);

  if(digitalRead(SWITCH_PIN) == LOW) {
    data.switchPress = true;
  }

  esp_now_send(receiverAddress, (uint8_t *) &data, sizeof(data));

  if(data.switchPress == true) {
    delay(500);
  } else {
    delay(50);
  }
}
