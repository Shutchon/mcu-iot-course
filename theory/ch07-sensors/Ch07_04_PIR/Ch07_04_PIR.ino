// ==================================================================
// รายวิชา 30-407-241-431 ไมโครคอนโทรลเลอร์และอินเทอร์เน็ตสรรพสิ่ง (Microcontroller and Internet of Things)
// เซนเซอร์ตรวจจับความเคลื่อนไหว PIR
// ที่มา: ภาคทฤษฎี — ตัวอย่างโค้ดจากหัวข้อ: 7.5 เซนเซอร์ตรวจจับความเคลื่อนไหว (PIR Sensor)
// ==================================================================

const int pirPin = 3;
const int ledPin = 9;

void setup() {
  pinMode(pirPin, INPUT);
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int motion = digitalRead(pirPin);

  if (motion == HIGH) {
    digitalWrite(ledPin, HIGH);
    Serial.println("ตรวจพบการเคลื่อนไหว!");
  } else {
    digitalWrite(ledPin, LOW);
  }
}
