// ==================================================================
// รายวิชา 30-407-241-431 ไมโครคอนโทรลเลอร์และอินเทอร์เน็ตสรรพสิ่ง (Microcontroller and Internet of Things)
// รับค่าจากคอมพิวเตอร์ด้วย Serial.read() และ Serial.available()
// ที่มา: ภาคทฤษฎี — ตัวอย่างโค้ดจากหัวข้อ: 6.3 การรับค่าจากคอมพิวเตอร์: `Serial.read()`
// ==================================================================

const int ledPin = 13;   // LED บนบอร์ด

void setup() {
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  if (Serial.available() > 0) {     // มีตัวอักษรรออยู่ไหม?
    char c = Serial.read();         // หยิบออกมา 1 ตัว

    if (c == '1') {
      digitalWrite(ledPin, HIGH);
      Serial.println("ไฟเปิดแล้ว");
    } else if (c == '0') {
      digitalWrite(ledPin, LOW);
      Serial.println("ไฟปิดแล้ว");
    }
  }
}
