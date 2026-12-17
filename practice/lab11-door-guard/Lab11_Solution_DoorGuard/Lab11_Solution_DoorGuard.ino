// ==================================================================
// รายวิชา 30-407-241-432 การฝึกปฏิบัติการไมโครคอนโทรลเลอร์และอินเทอร์เน็ตสรรพสิ่ง (Practice of Microcontroller and Internet of Things)
// เฉลย: ผู้เฝ้าประตูครบชุด (PIR + LCD + บัซเซอร์ + EEPROM) non-blocking
// ที่มา: ภาคปฏิบัติ — **โค้ดเต็ม:**
// ==================================================================

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <EEPROM.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

const int PIR = 2, BUZZER = 9, BTN = 7;

int today = 0, total = 0;
unsigned long cooldownUntil = 0;
unsigned long lastLcd = 0, lastSave = 0;
bool needSave = false, soundOn = true;

bool lastBtn = HIGH;
unsigned long pressStart = 0;
bool beepPhase = false;
unsigned long beepAt = 0;
int beepCount = 0;

void loadTotal() {
  byte flag;
  EEPROM.get(2, flag);
  if (flag != 123) {              // แฟลชครั้งแรก — ตั้งค่าเริ่มต้น
    total = 0;
    EEPROM.put(0, total);
    EEPROM.put(2, (byte)123);
  } else {
    EEPROM.get(0, total);
  }
}

void setup() {
  pinMode(PIR, INPUT);
  pinMode(BTN, INPUT_PULLUP);
  pinMode(BUZZER, OUTPUT);
  lcd.init(); lcd.backlight();
  loadTotal();
}

void loop() {
  // ── งาน 1+2: อ่าน PIR นับด้วย cooldown ──
  if (digitalRead(PIR) == HIGH && millis() >= cooldownUntil) {
    today++; total++;
    cooldownUntil = millis() + 4000;     // เงียบ 4 วิ
    needSave = true;
    if (soundOn) { beepCount = 2; beepAt = millis(); }   // ต่อคิวบี๊บ 2 ครั้ง
  }

  // ── งาน 3: บี๊บ 2 ครั้งแบบ millis ──
  if (beepCount > 0 && millis() - beepAt >= 80) {
    beepAt = millis();
    if (beepPhase) { noTone(BUZZER); beepCount--; }
    else           tone(BUZZER, 900, 70);
    beepPhase = !beepPhase;
  }

  // ── งาน 4: ปุ่มสั้น = toggle เสียง · ค้าง 3 วิ = รีเซ็ตยอดวันนี้ ──
  bool b = digitalRead(BTN);
  if (b == LOW && lastBtn == HIGH) pressStart = millis();
  if (b == LOW && millis() - pressStart >= 3000) {
    today = 0;
    pressStart = millis() + 100000;      // กันรีเซ็ตซ้ำระหว่างค้างต่อ
  }
  if (b == HIGH && lastBtn == LOW && millis() - pressStart < 3000) {
    soundOn = !soundOn;                  // ปล่อยก่อน 3 วิ = กดสั้น
  }
  lastBtn = b;

  // ── งาน 5: จอ ทุก 500 ms ──
  if (millis() - lastLcd >= 500) {
    lastLcd = millis();
    lcd.setCursor(0, 0);
    lcd.print("Today: ");
    lcd.print(today);
    lcd.print("   ");
    lcd.setCursor(0, 1);
    lcd.print("Total: ");
    lcd.print(total);
    lcd.print(soundOn ? "  S" : "  M");  // S = เสียงเปิด M = ปิด
    lcd.print(" ");
  }

  // ── งาน 6: บันทึก EEPROM เมื่อเปลี่ยนและพ้น 30 วิ ──
  if (needSave && millis() - lastSave >= 30000) {
    lastSave = millis();
    needSave = false;
    EEPROM.put(0, total);
  }
}
