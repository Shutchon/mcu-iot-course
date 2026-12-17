// ==================================================================
// รายวิชา 30-407-241-431 ไมโครคอนโทรลเลอร์และอินเทอร์เน็ตสรรพสิ่ง (Microcontroller and Internet of Things)
// เซนเซอร์วัดแสง LDR: อ่านค่าและเปิด-ปิดไฟอัตโนมัติ
// ที่มา: ภาคทฤษฎี — ตัวอย่างโค้ดจากหัวข้อ: 7.2 เซนเซอร์วัดแสงสว่าง (LDR) และไฟเปิด-ปิดอัตโนมัติ
// ==================================================================

const int ldrPin = A0;
const int ledPin = 9;             // ขา PWM เผื่ออยากปรับความสว่าง
const int darkThreshold = 300;    // ต่ำกว่าค่านี้ = ถือว่ามืด

void setup() {
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int light = analogRead(ldrPin);   // สว่าง = ค่าสูง, มืด = ค่าต่ำ

  Serial.print("ค่าความสว่าง: ");
  Serial.println(light);

  if (light < darkThreshold) {
    digitalWrite(ledPin, HIGH);     // มืดแล้ว เปิดไฟ
  } else {
    digitalWrite(ledPin, LOW);
  }

  delay(500);
}
