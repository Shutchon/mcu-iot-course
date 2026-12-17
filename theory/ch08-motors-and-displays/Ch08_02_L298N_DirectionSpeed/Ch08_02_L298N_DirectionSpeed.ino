// ==================================================================
// รายวิชา 30-407-241-431 ไมโครคอนโทรลเลอร์และอินเทอร์เน็ตสรรพสิ่ง (Microcontroller and Internet of Things)
// โมดูล L298N (H-Bridge): คุมทิศทางและความเร็วมอเตอร์ DC
// ที่มา: ภาคทฤษฎี — ตัวอย่างโค้ดจากหัวข้อ: 8.4 การควบคุมทิศทางและความเร็วของมอเตอร์
// ==================================================================

const int ENA = 5;     // ความเร็ว (PWM)
const int IN1 = 7;     // ทิศทาง
const int IN2 = 8;
const int potPin = A0;

void setup() {
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
}

// ฟังก์ชันช่วย: direction = 1 หน้า, -1 หลัง, 0 หยุด
void setMotor(int direction, int speed) {
  if (direction == 1) {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
  } else if (direction == -1) {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
  } else {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
  }
  analogWrite(ENA, speed);
}

void loop() {
  int speed = map(analogRead(potPin), 0, 1023, 0, 255);

  setMotor(1, speed);   // หมุนหน้า ความเร็วตามวอลลุ่ม
  delay(3000);
  setMotor(0, 0);       // พัก
  delay(1000);
  setMotor(-1, speed);  // ถอยหลัง
  delay(3000);
}
