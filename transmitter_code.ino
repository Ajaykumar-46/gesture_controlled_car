
#include <ESP8266WiFi.h>
#include <espnow.h>
#include <Wire.h>

// MPU6500 / MPU6050 compatible registers
#define MPU_ADDR 0x68

// Your receiver ESP8266 MAC address
uint8_t receiverAddress[] = {
  0x3C, 0x8A, 0x1F, 0x43, 0x2F, 0x9A
};

// Gesture message
typedef struct struct_message {
  char gesture;
} struct_message;

struct_message msg;

// Accelerometer values
int16_t ax, ay, az;

// Gesture threshold
const int THRESHOLD = 8000;

// Wake up sensor
bool initializeSensor() {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B);
  Wire.write(0x00);

  if (Wire.endTransmission() != 0) {
    return false;
  }

  delay(100);

  // Check sensor identity
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x75);

  if (Wire.endTransmission(false) != 0) {
    return false;
  }

  if (Wire.requestFrom((uint8_t)MPU_ADDR,
                       (uint8_t)1) != 1) {
    return false;
  }

  byte id = Wire.read();

  Serial.print("Sensor ID: 0x");
  Serial.println(id, HEX);

  if (id != 0x70 && id != 0x68) {
    Serial.println("Unexpected sensor identity!");
    return false;
  }

  return true;
}

// Read accelerometer values
bool readSensor() {

  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);

  if (Wire.endTransmission(false) != 0) {
    return false;
  }

  if (Wire.requestFrom((uint8_t)MPU_ADDR,
                       (uint8_t)6) != 6) {
    return false;
  }

  ax = (int16_t)((Wire.read() << 8) | Wire.read());
  ay = (int16_t)((Wire.read() << 8) | Wire.read());
  az = (int16_t)((Wire.read() << 8) | Wire.read());

  return true;
}

void setup() {

  Serial.begin(115200);

  // MPU I2C connections
  Wire.begin(D2, D1);
  Wire.setClock(100000);

  delay(500);

  Serial.println();
  Serial.println("Gesture Car Transmitter");

  if (!initializeSensor()) {
    Serial.println("Sensor initialization failed!");
    while (true) {
      delay(1000);
    }
  }

  Serial.println("Sensor initialized successfully!");

  // ESP-NOW initialization
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();

  if (esp_now_init() != 0) {
    Serial.println("ESP-NOW initialization failed!");
    while (true) {
      delay(1000);
    }
  }

  esp_now_set_self_role(ESP_NOW_ROLE_CONTROLLER);

  if (esp_now_add_peer(receiverAddress,
                       ESP_NOW_ROLE_SLAVE,
                       1, NULL, 0) != 0) {
    Serial.println("Failed to add receiver!");
    while (true) {
      delay(1000);
    }
  }

  Serial.println("ESP-NOW ready!");
}

void loop() {

  if (!readSensor()) {
    Serial.println("Sensor reading failed!");
    delay(200);
    return;
  }

  // Gesture detection
  if (ax > THRESHOLD) {
    msg.gesture = 'R';
  }
  else if (ax < -THRESHOLD) {
    msg.gesture = 'L';
  }
  else if (ay > THRESHOLD) {
    msg.gesture = 'B';
  }
  else if (ay < -THRESHOLD) {
    msg.gesture = 'F';
  }
  else {
    msg.gesture = 'S';
  }

  // Send gesture to receiver
  esp_now_send(receiverAddress,
               (uint8_t *)&msg,
               sizeof(msg));

  // Display readings
  Serial.print("AX: ");
  Serial.print(ax);

  Serial.print(" | AY: ");
  Serial.print(ay);

  Serial.print(" | AZ: ");
  Serial.print(az);

  Serial.print(" | Gesture: ");
  Serial.println(msg.gesture);

  delay(200);
}
