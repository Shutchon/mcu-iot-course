// ==================================================================
// รายวิชา 30-407-241-431 ไมโครคอนโทรลเลอร์และอินเทอร์เน็ตสรรพสิ่ง (Microcontroller and Internet of Things)
// อัลกอริทึมหลบหลีกสิ่งกีดขวางอัตโนมัติแบบสมบูรณ์
// ที่มา: ภาคทฤษฎี — ตัวอย่างโค้ดจากหัวข้อ: 12.5 อัลกอริทึมการหลบหลีกอัตโนมัติ
// ==================================================================

// (โค้ดไฟล์นี้ประกอบเป็นโปรแกรมเดียวโดยผู้จัด repo: รวมโค้ดจากหัวข้อ 12.3 + 12.4
//  — ส่วน loop() ท้ายไฟล์คือโค้ดต้นฉบับจากหัวข้อ 12.5)
#include <Servo.h>

// ── จากหัวข้อ 12.3: แพทเทิร์นการเคลื่อนที่ (โมดูล L298N) ──
const int ENA = 5, IN1 = 7, IN2 = 8, IN3 = 12, IN4 = 13;

// ── จากหัวข้อ 12.4: เรดาร์สแกน (HC-SR04 บนเซอร์โว) ──
const int TRIG = 11;
const int ECHO_PIN = A1;
Servo scanServo;

void setup() {
  pinMode(ENA, OUTPUT); pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  scanServo.attach(9);
  scanServo.write(90);          // เริ่มที่มองตรง
  Serial.begin(9600);
}

// ── ฟังก์ชันการเคลื่อนที่ (จากหัวข้อ 12.3) ──
// ล้อซ้าย: dir = 1 หน้า, -1 ถอย, 0 หยุด | ล้อขวาเช่นกัน
void setLeft(int dir) {
  digitalWrite(IN1, dir == 1 ? HIGH : LOW);
  digitalWrite(IN2, dir == -1 ? HIGH : LOW);
}
void setRight(int dir) {
  digitalWrite(IN3, dir == 1 ? HIGH : LOW);
  digitalWrite(IN4, dir == -1 ? HIGH : LOW);
}
void forward(int speed)  { setLeft(1); setRight(1);  analogWrite(ENA, speed); }
void backward(int speed) { setLeft(-1); setRight(-1); analogWrite(ENA, speed); }
void stopAll()           { setLeft(0); setRight(0); }
void turnLeft()          { setLeft(0); setRight(1); analogWrite(ENA, 200); }
void turnRight()         { setLeft(1); setRight(0); analogWrite(ENA, 200); }

// ── เรดาร์ (จากหัวข้อ 12.4) ──
int readDistance() {
  digitalWrite(TRIG, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  unsigned long duration = pulseIn(ECHO_PIN, HIGH);
  return duration * 0.0343 / 2;
}
int scanAt(int angle) {
  scanServo.write(angle);
  delay(300);                  // รอเซอร์โว หมุนถึงตำแหน่ง
  return readDistance();
}

// ── อัลกอริทึมหลบหลีก (หัวข้อ 12.5 — โค้ดต้นฉบับ) ──

const int SAFE_DISTANCE = 20;    // ซม. — เริ่มหลบเมื่อใกล้กว่านี้

void loop() {
  int front = scanAt(90);        // มองตรง (เซอร์โว อยู่แล้ว)

  if (front > SAFE_DISTANCE) {
    forward(180);               // ทางว่าง → ไปต่อ
    return;                     // กลับไป loop เร็วๆ ไม่ต้องรอ
  }

  // เจอของ! หยุดก่อน (ความปลอดภัยอันดับหนึ่ง)
  stopAll();
  delay(100);

  // สแกนหาทางว่าง
  int left  = scanAt(180);
  int right = scanAt(0);
  scanAt(90);                    // กลับมามองตรง

  if (left > right && left > SAFE_DISTANCE) {
    turnLeft();  delay(400);     // ซ้ายว่างกว่า → เลี้ยวซ้าย
  } else if (right > SAFE_DISTANCE) {
    turnRight(); delay(400);     // ขวาว่าง → เลี้ยวขวา
  } else {
    backward(180); delay(500);   // ทั้งคู่แคบ → ถอย
    turnRight();  delay(800);    // แล้วหมุนกลับ
  }
}
