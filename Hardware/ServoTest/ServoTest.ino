// PawsAndPlay - servo denemesi (Wi-Fi gerektirmez)
// Sinyal: GPIO13. Acilista 10 sn kapali bekler: klapeyi bu sirada takin.
#include <ESP32Servo.h>

const int SERVO_PIN = 13;
const int CLOSED_ANGLE = 0;
const int OPEN_ANGLE = 90;
Servo gate;

void setup() {
  Serial.begin(115200);
  gate.attach(SERVO_PIN);
  gate.write(CLOSED_ANGLE);
  Serial.println("Kapali: klapeyi takmak icin 10 sn");
  delay(10000);
}

void loop() {
  Serial.println("Acik");
  gate.write(OPEN_ANGLE);
  delay(1000);
  Serial.println("Kapali");
  gate.write(CLOSED_ANGLE);
  delay(3000);
}
