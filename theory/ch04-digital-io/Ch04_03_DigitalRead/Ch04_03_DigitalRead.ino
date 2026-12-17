// ==================================================================
// รายวิชา 30-407-241-431 ไมโครคอนโทรลเลอร์และอินเทอร์เน็ตสรรพสิ่ง (Microcontroller and Internet of Things)
// รับค่าอินพุตด้วย digitalRead(): ปุ่มกดคุมไฟ LED
// ที่มา: ภาคทฤษฎี — ตัวอย่างโค้ดจากหัวข้อ: 4.3 การรับค่าอินพุต: `digitalRead()`
// ==================================================================

const int buttonPin = 2;
const int ledPin = 8;

void setup() {
  pinMode(buttonPin, INPUT);
  pinMode(ledPin, OUTPUT);
}

void loop() {
  int buttonState = digitalRead(buttonPin); // อ่านค่าจากขา 2 มาเก็บไว้

  if (buttonState == HIGH) { 
    digitalWrite(ledPin, HIGH); // ถ้ากดปุ่ม ให้ไฟติด
  } else {
    digitalWrite(ledPin, LOW);  // ถ้าไม่ได้กดปุ่ม ให้ไฟดับ
  }
}
