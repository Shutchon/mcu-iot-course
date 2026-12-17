// ==================================================================
// รายวิชา 30-407-241-431 ไมโครคอนโทรลเลอร์และอินเทอร์เน็ตสรรพสิ่ง (Microcontroller and Internet of Things)
// เซนเซอร์วัดระยะอัลตราโซนิก HC-SR04
// ที่มา: ภาคทฤษฎี — ตัวอย่างโค้ดจากหัวข้อ: 7.3 เซนเซอร์วัดระยะทางอัลตราโซนิก (HC-SR04)
// ==================================================================

const int trigPin = 11;
const int echoPin = 12;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  Serial.begin(9600);
}

void loop() {
  // ยิงพัลส์ 10 ไมโครวินาทีเข้าขา TRIG เพื่อสั่งให้เซนเซอร์ยิงเสียง
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // วัดความกว้างพัลส์ที่ขา ECHO (หน่วยไมโครวินาที)
  unsigned long duration = pulseIn(echoPin, HIGH);

  // เสียงเดินทาง 0.0343 ซม./µs และเดินไป-กลับ จึงหาร 2
  int distance = duration * 0.0343 / 2;

  Serial.print("ระยะ: ");
  Serial.print(distance);
  Serial.println(" ซม.");
  delay(500);
}
