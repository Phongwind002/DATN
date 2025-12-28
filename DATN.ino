#include <Wire. h>
// Định nghĩa các chân
#define BUTTON_PIN 5
#define BUZZER_PIN 4
#define LED_RUNNING_PIN 18
#define LED_DONE_PIN 27
#define LED_ERROR_PIN 25
#define RELAY_HEAT_PIN 27
#define RELAY_WATER_PIN 26
#define SENSOR_HEAT_PIN 4
#define SENSOR_WATER_PIN 5

// Định nghĩa các trạng thái
#define STATUS_RUNNING 0
#define STATUS_DONE 1
#define STATUS_ERROR 2

// Khởi tạo biến trạng thái
int status = STATUS_RUNNING;

void setup() {
  pinMode(BUTTON_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_RUNNING_PIN, OUTPUT);
  pinMode(LED_DONE_PIN, OUTPUT);
  pinMode(LED_ERROR_PIN, OUTPUT);
  pinMode(RELAY_HEAT_PIN, OUTPUT);
  pinMode(RELAY_WATER_PIN, OUTPUT);
  pinMode(SENSOR_HEAT_PIN, INPUT);
  pinMode(SENSOR_WATER_PIN, INPUT);
  
  // Khởi động hệ thống
  digitalWrite(BUZZER_PIN, HIGH);
  delay(1000);
  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(LED_RUNNING_PIN, HIGH);
}

void loop() {
  // Kiểm tra cảm biến
  if (digitalRead(SENSOR_HEAT_PIN) == HIGH || digitalRead(SENSOR_WATER_PIN) == HIGH) {
    status = STATUS_ERROR;
  }
  
  // Xử lý trạng thái
  switch (status) {
    case STATUS_RUNNING:
      // Điều khiển rơ le
      digitalWrite(RELAY_HEAT_PIN, HIGH);
      delay(10000);
      digitalWrite(RELAY_HEAT_PIN, LOW);
      delay(30000);
      break;
    case STATUS_DONE:
      // Kết thúc quá trình
      digitalWrite(LED_RUNNING_PIN, LOW);
      digitalWrite(LED_DONE_PIN, HIGH);
      for (int i = 0; i < 5; i++) {
        digitalWrite(BUZZER_PIN, HIGH);
        delay(1000);
        digitalWrite(BUZZER_PIN, LOW);
        delay(1000);
      }
      break;
    case STATUS_ERROR:
      // Xử lý lỗi
      digitalWrite(LED_RUNNING_PIN, LOW);
      digitalWrite(LED_ERROR_PIN, HIGH);
      digitalWrite(BUZZER_PIN, HIGH);
      delay(2000);
      digitalWrite(BUZZER_PIN, LOW);
      break;
  }
}
