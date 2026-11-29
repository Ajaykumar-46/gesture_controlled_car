
#include <ESP8266WiFi.h>
#include <espnow.h>
#include <user_interface.h>

// L298N motor pins
#define IN1 D1
#define IN2 D2
#define IN3 D5
#define IN4 D6

// Received gesture
volatile char receivedGesture = 'S';
volatile bool newCommand = false;

unsigned long lastCommandTime = 0;

// ESP-NOW receive callback
void OnDataRecv(uint8_t *mac, uint8_t *incomingData,
                uint8_t len) {

  if (len == sizeof(char)) {
    receivedGesture = incomingData[0];
    newCommand = true;
    lastCommandTime = millis();
  }
}

// Stop both motors
void stopCar() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

// Move forward
void forward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

// Move backward
void backward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

// Turn left
void left() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

// Turn right
void right() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void setup() {

  Serial.begin(115200);

  // Configure motor pins
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  stopCar();

  // Initialize WiFi
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();

  // Match transmitter's ESP-NOW channel
  wifi_set_channel(1);

  Serial.print("Receiver MAC: ");
  Serial.println(WiFi.macAddress());

  // Initialize ESP-NOW
  if (esp_now_init() != 0) {
    Serial.println("ESP-NOW initialization failed!");
    return;
  }

  esp_now_set_self_role(ESP_NOW_ROLE_SLAVE);

  esp_now_register_recv_cb(OnDataRecv);

  Serial.println("Receiver ready!");
  Serial.println("Waiting for gestures...");
}

void loop() {

  char gesture;

  if (newCommand) {
    noInterrupts();
    gesture = receivedGesture;
    newCommand = false;
    interrupts();

    Serial.print("Received gesture: ");
    Serial.println(gesture);

    switch (gesture) {

      case 'F':
        forward();
        Serial.println("Moving Forward");
        break;

      case 'B':
        backward();
        Serial.println("Moving Backward");
        break;

      case 'L':
        left();
        Serial.println("Turning Left");
        break;

      case 'R':
        right();
        Serial.println("Turning Right");
        break;

      case 'S':
        stopCar();
        Serial.println("STOP");
        break;

      default:
        stopCar();
        Serial.println("Unknown command");
        break;
    }
  }

  // Safety: stop if transmitter signal is lost
  if (millis() - lastCommandTime > 1000) {
    stopCar();
  }
}
