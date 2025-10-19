#include <ESP8266WiFi.h>
#include <espnow.h>

uint8_t broadcastAddress[] = {0x48,0x55,0x19,0x12,0x49,0x27};

const int motor1Pin1 = D2; 
const int motor1Pin2 = D3; 
const int enable1Pin = D4; 
int limit1 = 0;

const int motor2Pin1 = D7; 
const int motor2Pin2 = D6; 
const int enable2Pin = D8; 
int limit2 = 0;

typedef struct struct_message {
  byte xAxisValue;
  byte yAxisValue;
  byte limit1;
  byte limit2;
  byte switchPress;
} struct_message;

struct_message data;

const int DEADZONE = 20;

void OnDataRecv(uint8_t *mac, uint8_t *incomingData, uint8_t length) {
  if(length == 0) {
    return;
  }
  memcpy(&data, incomingData, sizeof(data));
}

void setup() {
  Serial.begin(115200);
  delay(1000);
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

  pinMode(motor1Pin1, OUTPUT);
  pinMode(motor1Pin2, OUTPUT);
  pinMode(enable1Pin, OUTPUT);

  pinMode(motor2Pin1, OUTPUT);
  pinMode(motor2Pin2, OUTPUT);
  pinMode(enable2Pin, OUTPUT);

  stopMotors();
}

void loop() {
  int x = data.xAxisValue; // mid (no turn)
  int y = data.yAxisValue; // forward

  limit1 = data.limit1;
  limit2 = data.limit2;

  drive(x, y);
  delay(100);
}
void drive(int x, int y) {
  // Center joystick values around -127..127
  int forward = y - 128;   // forward/back
  int turn    = x - 128;   // left/right

  // Deadzone handling
  if (abs(forward) < DEADZONE) forward = 0;
  if (abs(turn) < DEADZONE) turn = 0;

  // Motor speed mixing
  int leftSpeed  = forward + turn;
  int rightSpeed = forward - turn;

  // Limit values
  leftSpeed  = constrain(leftSpeed, -127, 127);
  rightSpeed = constrain(rightSpeed, -127, 127);

  Serial.print(leftSpeed);
  Serial.print(" / ");
  Serial.println(rightSpeed);

  setMotor(enable1Pin, motor1Pin1, motor1Pin2, leftSpeed, limit1);
  setMotor(enable2Pin, motor2Pin1, motor2Pin2, rightSpeed, limit2);
}

// --- Motor control helper ---
void setMotor(int pwmPin, int in1, int in2, int speed, int limit) {
  if (speed > 0) {
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
    analogWrite(pwmPin, map(speed, 0, 127, 0, 255)-limit);
  } else if (speed < 0) {
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
    analogWrite(pwmPin, map(-speed, 0, 127, 0, 255)-limit);
  } else {
    digitalWrite(in1, LOW);
    digitalWrite(in2, LOW);
    analogWrite(pwmPin, 0);
  }
}

void stopMotors() {
  digitalWrite(motor1Pin1, LOW);
  digitalWrite(motor1Pin2, LOW);
  analogWrite(enable1Pin, 0);

  digitalWrite(motor2Pin1, LOW);
  digitalWrite(motor2Pin1, LOW);
  analogWrite(enable2Pin, 0);
}
