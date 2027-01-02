// PawsAndPlay - Arduino Uno/Nano (ATmega328P) mama kabi, USB surumu
// ESP32'nin yedegi: Wi-Fi yok, laptoptaki Tools/arduino_bridge.py USB'den konusur ve oyuna ayni HTTP API'yi sunar.
// Seri protokol (115200, satir sonu \n):
//   STATUS -> 200 {"portionsToday":n,"maxPerDay":n,"cooldownLeft":sn}
//   FEED   -> 200 {...} dokuldu | 429 {...} bekleme/gunluk limit
// ESP32 surumundeki gibi limitler oyunda degil BURADA uygulanir.
// Baglanti: servo turuncu -> 9, kirmizi -> 5V, kahverengi -> GND. Kart yeniden basliyorsa servoya ayri 5 V verin, GND'leri birlestirin.

const int SERVO_PIN = 9;                         // degistirmeyin: Timer1'in donanim PWM cikisi (OC1A)
const int CLOSED_ANGLE = 10;                     // ESP32Feeder.ino ile ayni
const int OPEN_ANGLE = 100;
const unsigned long OPEN_MS = 2000;
const unsigned long COOLDOWN_MS = 10UL * 1000;
const int MAX_PER_DAY = 20;
const unsigned long DAY_MS = 24UL * 60 * 60 * 1000;

int portionsToday = 0;
unsigned long dayStart = 0;
unsigned long lastFeed = 0;
bool fedOnce = false;

// 0-180 derece = 544-2400 us darbe (ESP32Servo ile ayni aralik). Timer1 0,5 us adimla sayar.
void writeAngle(int angle) {
  OCR1A = 2 * map(angle, 0, 180, 544, 2400);
}

void attachServo() {
  TCCR1A = _BV(COM1A1) | _BV(WGM11);             // hizli PWM, ust sinir ICR1
  TCCR1B = _BV(WGM13) | _BV(WGM12) | _BV(CS11);  // bolucu 8
  ICR1 = 39999;                                  // 20 ms = 50 Hz
  writeAngle(CLOSED_ANGLE);
  pinMode(SERVO_PIN, OUTPUT);
}

unsigned long cooldownLeftMs() {
  if (!fedOnce) return 0;
  unsigned long elapsed = millis() - lastFeed;
  return elapsed >= COOLDOWN_MS ? 0 : COOLDOWN_MS - elapsed;
}

void rollDay() {
  if (millis() - dayStart >= DAY_MS) {
    dayStart = millis();
    portionsToday = 0;
  }
}

void sendStatus(int code) {
  Serial.print(code);
  Serial.print(F(" {\"portionsToday\":"));
  Serial.print(portionsToday);
  Serial.print(F(",\"maxPerDay\":"));
  Serial.print(MAX_PER_DAY);
  Serial.print(F(",\"cooldownLeft\":"));
  Serial.print(cooldownLeftMs() / 1000);
  Serial.println('}');
}

void feed() {
  if (portionsToday >= MAX_PER_DAY || cooldownLeftMs() > 0) {
    sendStatus(429);
    return;
  }
  writeAngle(OPEN_ANGLE);
  delay(OPEN_MS);
  writeAngle(CLOSED_ANGLE);
  portionsToday++;
  lastFeed = millis();
  fedOnce = true;
  sendStatus(200);
}

void setup() {
  attachServo();
  Serial.begin(115200);
  Serial.println(F("HAZIR"));
}

void loop() {
  if (!Serial.available()) return;
  String cmd = Serial.readStringUntil('\n');
  cmd.trim();
  rollDay();
  if (cmd == "STATUS") sendStatus(200);
  else if (cmd == "FEED") feed();
  else if (cmd.length()) Serial.println(F("400 {\"error\":\"bilinmeyen komut\"}"));
}
