// ==================================================================
// รายวิชา 30-407-241-431 ไมโครคอนโทรลเลอร์และอินเทอร์เน็ตสรรพสิ่ง (Microcontroller and Internet of Things)
// แล็บ: ไฟ Toggle ด้วยปุ่มเดียว (กดสลับเปิด-ปิด)
// ที่มา: ภาคทฤษฎี — ตัวอย่างโค้ดจากหัวข้อ: 4.7 Lab Exercise: ไฟ Toggle ด้วยปุ่มเดียว
// ==================================================================

const int buttonPin = 2;
const int ledPin = 8;
int lastState = LOW;

void setup() {
  pinMode(buttonPin, INPUT);
  pinMode(ledPin, OUTPUT);
}

void loop() {
  int state = digitalRead(buttonPin);
  if (state == HIGH && lastState == LOW) {
    digitalWrite(ledPin, !digitalRead(ledPin)); // สลับไฟตอน "เพิ่งกด"
  }
  lastState = state;
}
