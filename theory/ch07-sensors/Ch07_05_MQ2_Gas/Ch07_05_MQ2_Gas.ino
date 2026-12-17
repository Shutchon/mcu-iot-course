// ==================================================================
// รายวิชา 30-407-241-431 ไมโครคอนโทรลเลอร์และอินเทอร์เน็ตสรรพสิ่ง (Microcontroller and Internet of Things)
// เซนเซอร์ตรวจจับแก๊สและควัน MQ-2
// ที่มา: ภาคทฤษฎี — ตัวอย่างโค้ดจากหัวข้อ: 7.6 เซนเซอร์เพิ่มเติมที่น่ารู้จัก
// ==================================================================

const int gasPin = A1;
const int ledPin = 9;

void setup() {
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int smoke = analogRead(gasPin);   // ยิ่งมีแก๊ส/ควัน ค่ายิ่งสูง

  Serial.print("ค่าควัน: ");
  Serial.println(smoke);

  if (smoke > 400) {                // ปรับเกณฑ์ตามอากาศจริงของห้อง
    digitalWrite(ledPin, HIGH);     // เตือนภัย (จริงจังก็ต่อ Buzzer)
  } else {
    digitalWrite(ledPin, LOW);
  }
  delay(500);
}
