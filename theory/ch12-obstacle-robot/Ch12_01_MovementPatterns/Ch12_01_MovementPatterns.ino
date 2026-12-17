// ==================================================================
// รายวิชา 30-407-241-431 ไมโครคอนโทรลเลอร์และอินเทอร์เน็ตสรรพสิ่ง (Microcontroller and Internet of Things)
// หุ่นยนต์: ฟังก์ชันแพทเทิร์นการเคลื่อนที่ (หน้า/ถอย/เลี้ยว)
// ที่มา: ภาคทฤษฎี — ตัวอย่างโค้ดจากหัวข้อ: 12.3 โค้ดแพทเทิร์นการเคลื่อนที่
// ==================================================================

const int ENA = 5, IN1 = 7, IN2 = 8, IN3 = 12, IN4 = 13;

void setup() {
  pinMode(ENA, OUTPUT); pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
}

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

// (เพิ่มโดยผู้จัด repo เพื่อให้คอมไพล์และทำงานได้ — โค้ดต้นฉบับในหนังสือไม่มีส่วนนี้)
void loop() {
  // ลองสั่งการเคลื่อนที่ เช่น: forward(200); delay(1000); stopAll();
  // (การเรดาร์สแกนและอัลกอริทึมหลบหลีกอยู่ใน Ch12_02 และ Ch12_03)
}
