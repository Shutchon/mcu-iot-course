// ==================================================================
// รายวิชา 30-407-241-432 การฝึกปฏิบัติการไมโครคอนโทรลเลอร์และอินเทอร์เน็ตสรรพสิ่ง (Practice of Microcontroller and Internet of Things)
// เฉลยขั้นที่ 3-4: เซอร์โวจำตำแหน่งด้วย EEPROM (idle timer 1 วินาที)
// ที่มา: ภาคปฏิบัติ — **โค้ดเต็ม (ขั้นที่ 3-4):**
// ==================================================================

#include <Servo.h>
#include <EEPROM.h>

Servo servo;
const int PIN_LEFT = 7, PIN_RIGHT = 8;

int angle = 90;
unsigned long lastMove = 0;
bool needSave = false;
int writeCount = 0;

bool lastL = HIGH, lastR = HIGH;

void setup() {
  Serial.begin(9600);
  pinMode(PIN_LEFT, INPUT_PULLUP);
  pinMode(PIN_RIGHT, INPUT_PULLUP);

  EEPROM.get(0, angle);
  if (angle < 0 || angle > 180) angle = 90;   // ข้อมูลเสีย → default

  servo.attach(9);
  servo.write(angle);
}

void loop() {
  bool l = digitalRead(PIN_LEFT), r = digitalRead(PIN_RIGHT);
  int step = 0;
  if (l == LOW && lastL == HIGH) step = -15;   // debounce แบบขอบขาขึ้น
  if (r == LOW && lastR == HIGH) step = +15;
  lastL = l; lastR = r;

  if (step != 0) {
    angle = constrain(angle + step, 0, 180);
    servo.write(angle);
    lastMove = millis();
    needSave = true;
  }

  // หยุดนิ่งครบ 1 วินาที และยังมีค่ารอบันทึก → เขียนครั้งเดียว
  if (needSave && millis() - lastMove >= 1000) {
    EEPROM.put(0, angle);
    needSave = false;
    writeCount++;
    Serial.print("บันทึกมุม ");
    Serial.print(angle);
    Serial.print(" (ครั้งที่ ");
    Serial.print(writeCount);
    Serial.println(")");
  }
}
