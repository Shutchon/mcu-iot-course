// ==================================================================
// รายวิชา 30-407-241-431 ไมโครคอนโทรลเลอร์และอินเทอร์เน็ตสรรพสิ่ง (Microcontroller and Internet of Things)
// ตัวแปรและชนิดข้อมูล: Global/Local variable
// ที่มา: ภาคทฤษฎี — ตัวอย่างโค้ดจากหัวข้อ: 3.1 ตัวแปร (Variables) และชนิดข้อมูล (Data Types)
// ==================================================================

// การประกาศตัวแปรนอก setup() และ loop() จะทำให้มันเป็น Global Variable (ใช้ได้ทุกที่)
int ledPin = 13;       // สร้างกล่องชื่อ ledPin ใส่เลข 13
int blinkDelay = 1000; // สร้างกล่องชื่อ blinkDelay ใส่เลข 1000

// หากเป็นค่าที่ "ห้ามเปลี่ยนเด็ดขาด" เรามักเติมคำว่า const ไว้ข้างหน้าเพื่อความปลอดภัย
const int buttonPin = 2;

void setup() {
  pinMode(ledPin, OUTPUT);
}

void loop() {
  digitalWrite(ledPin, HIGH);
  delay(blinkDelay);         // ใช้ตัวแปรแทนตัวเลข 1000

  digitalWrite(ledPin, LOW);
  delay(blinkDelay);

  // เราสามารถเปลี่ยนค่าในกล่องได้ตลอดเวลา!
  // เช่น ลดเวลาลงทีละ 100 ms เพื่อให้ไฟกะพริบเร็วขึ้นเรื่อยๆ
  blinkDelay = blinkDelay - 100;

  // ป้องกันไม่ให้ค่าติดลบ
  if (blinkDelay <= 0) {
    blinkDelay = 1000; // รีเซ็ตกลับเป็น 1000
  }
}
