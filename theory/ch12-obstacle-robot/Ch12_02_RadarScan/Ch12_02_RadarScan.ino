// ==================================================================
// รายวิชา 30-407-241-431 ไมโครคอนโทรลเลอร์และอินเทอร์เน็ตสรรพสิ่ง (Microcontroller and Internet of Things)
// เรดาร์สแกน: HC-SR04 บนเซอร์โว วัดระยะ 3 ทิศ
// ที่มา: ภาคทฤษฎี — ตัวอย่างโค้ดจากหัวข้อ: 12.4 เรดาร์สแกน: HC-SR04 บนเซอร์โว
// ==================================================================

#include <Servo.h>

const int TRIG = 11;
const int ECHO_PIN = A1;
Servo scanServo;

void setup() {
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  scanServo.attach(9);
  scanServo.write(90);          // เริ่มที่มองตรง
  Serial.begin(9600);
}

int readDistance() {
  digitalWrite(TRIG, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  unsigned long duration = pulseIn(ECHO_PIN, HIGH);
  return duration * 0.0343 / 2;
}

// สแกนหาทางว่าง: หมุนไปมุมที่กำหนด วัดระยะ แล้วคืนค่าระยะ
int scanAt(int angle) {
  scanServo.write(angle);
  delay(300);                  // รอเซอร์โว หมุนถึงตำแหน่ง
  return readDistance();
}

// (เพิ่มโดยผู้จัด repo เพื่อให้คอมไพล์และทำงานได้ — โค้ดต้นฉบับในหนังสือไม่มีส่วนนี้)
void loop() {
  // สาธิตการสแกน 3 ทิศ: ซ้าย (180°) → ตรง (90°) → ขวา (0°)
  Serial.print("L:");  Serial.print(scanAt(180));
  Serial.print("  F:"); Serial.print(scanAt(90));
  Serial.print("  R:"); Serial.println(scanAt(0));
  delay(500);
}
