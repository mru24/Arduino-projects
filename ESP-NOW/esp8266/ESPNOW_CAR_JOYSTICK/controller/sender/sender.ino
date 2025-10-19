#include <ESP8266WiFi.h>
#include <espnow.h>

#define X_AXIS_PIN D8
#define Y_AXIS_PIN D7
#define SWITCH_PIN D6

uint8_t receiverAddress[] = {0xAC,0x0B,0xFB,0xCF,0x94,0x92};

typedef struct struct_message {
  long xAxisValue;
  long yAxisValue;
  byte switchPress;
} struct_message;

struct_message data;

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

void OnDataSent(uint8_t *mac_addr, uint8_t sendStatus) {
  Serial.print("Last packet sent status: ");
  if(sendStatus == 0) {
    Serial.println("Delivery success");
  } else {
    Serial.println("Delivery fail");
  }
}

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);

  if(esp_now_init() != 0) {
    Serial.println("Error initiating ESP-NOW");
    return;
  }
  esp_now_set_self_role(ESP_NOW_ROLE_CONTROLLER);
  esp_now_register_send_cb(OnDataSent);

  esp_now_add_peer(receiverAddress,ESP_NOW_ROLE_SLAVE,1,NULL,0);

  pinMode(SWITCH_PIN, INPUT_PULLUP);
}

void loop() {
  // data.xAxisValue = mapAdnAdjustJoystickValues(analogRead(X_AXIS_PIN),false);
  // data.yAxisValue = mapAdnAdjustJoystickValues(analogRead(Y_AXIS_PIN),false);
  data.xAxisValue = analogRead(X_AXIS_PIN); 
  data.yAxisValue = analogRead(Y_AXIS_PIN); 
  Serial.print(data.xAxisValue);
  Serial.print(" ");
  Serial.println(data.yAxisValue);
  data.switchPress = false;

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
