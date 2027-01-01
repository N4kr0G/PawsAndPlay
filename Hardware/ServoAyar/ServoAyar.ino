// PawsAndPlay - klape acilarini bulma (Wi-Fi gerektirmez, sinyal: GPIO13)
// Serial Monitor 115200. Komutlar:
//   0-180 : o aciya git        + / - : 2 derece ileri / geri
//   k     : bu aciyi KAPALI yap    a : bu aciyi ACIK yap
//   s2000 : acik kalma suresini 2000 ms yap (200-4000)
//   t     : kapali-acik-kapali dene
// Bulunan degerler ESP32Feeder.ino icindeki CLOSED_ANGLE, OPEN_ANGLE ve OPEN_MS'e yazilir.
#include <ESP32Servo.h>

const int SERVO_PIN = 13;
Servo gate;
int angle = 10;  // 0 yerine 10: kapali konumu iki yone de ayarlayacak pay kalir
int closedAngle = 10;
int openAngle = 100;
int openMs = 2000;

void go(int target) {
  angle = constrain(target, 0, 180);
  gate.write(angle);
}

void report() {
  Serial.printf("Su an: %d | KAPALI: %d | ACIK: %d | SURE: %d ms\n", angle, closedAngle, openAngle, openMs);
}

void setup() {
  Serial.begin(115200);
  Serial.setTimeout(50);
  gate.attach(SERVO_PIN);
  go(closedAngle);
  Serial.println("\nKomutlar: 0-180, +, -, k (kapali yap), a (acik yap), s2000 (sure), t (dene)");
  report();
}

void loop() {
  if (!Serial.available()) return;
  String cmd = Serial.readStringUntil('\n');
  cmd.trim();
  if (cmd.length() == 0) return;

  if (cmd == "+") go(angle + 2);
  else if (cmd == "-") go(angle - 2);
  else if (cmd == "k") closedAngle = angle;
  else if (cmd == "a") openAngle = angle;
  else if (cmd[0] == 's' && cmd.length() > 1 && isDigit(cmd[1])) openMs = constrain(cmd.substring(1).toInt(), 200, 4000);
  else if (cmd == "t") {
    go(closedAngle);
    delay(1000);
    go(openAngle);
    delay(openMs);
    go(closedAngle);
  }
  else if (isDigit(cmd[0])) go(cmd.toInt());
  else Serial.println("Anlasilmadi: " + cmd);
  report();
}
