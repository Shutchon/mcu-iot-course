// ==================================================================
// รายวิชา 30-407-241-432 การฝึกปฏิบัติการไมโครคอนโทรลเลอร์และอินเทอร์เน็ตสรรพสิ่ง (Practice of Microcontroller and Internet of Things)
// เฉลย: เครื่องวัดระยะ HC-SR04 + LCD + เสียงเตือนแปรผัน
// ที่มา: ภาคปฏิบัติ — **โค้ดเต็ม:**
// ==================================================================

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);   // ถ้าไม่ขึ้นลอง 0x3F

const int TRIG = 12, ECHO = 13, BUZZER = 9;
unsigned long lastRefresh = 0;
unsigned long lastBeep = 0;

int readDistance() {
  digitalWrite(TRIG, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  unsigned long duration = pulseIn(ECHO, HIGH, 30000);  // timeout 30 ms
  if (duration == 0) return 100;                        // วัดไม่ได้ = ไกลเต็มที่
  return duration * 0.0343 / 2;
}

void setup() {
  pinMode(TRIG, OUTPUT); pinMode(ECHO, INPUT);
  pinMode(BUZZER, OUTPUT);
  lcd.init(); lcd.backlight();
}

void loop() {
  int cm = readDistance();
  if (cm > 100) cm = 100;

  // จอ: รีเฟรชทุก 250 ms
  if (millis() - lastRefresh >= 250) {
    lastRefresh = millis();
    lcd.setCursor(0, 0);
    lcd.print("Range: ");
    lcd.print(cm);
    lcd.print(" cm   ");

    int bars = map(cm, 0, 100, 16, 0);    // ใกล้ = แถบสั้น
    lcd.setCursor(0, 1);
    for (int i = 0; i < 16; i++) lcd.print(i < bars ? "#" : ".");
  }

  // เสียง: ยิ่งใกล้ยิ่งถี่และยิ่งเสียงสูง
  if (cm < 100) {
    int interval = map(cm, 0, 100, 150, 800);   // ใกล้ = รอบสั้น
    if (millis() - lastBeep >= interval) {
      lastBeep = millis();
      int freq = map(cm, 0, 100, 1200, 300);    // ใกล้ = ความถี่สูง
      tone(BUZZER, freq, 60);
    }
  }
}
