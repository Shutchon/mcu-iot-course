// ==================================================================
// รายวิชา 30-407-241-431 ไมโครคอนโทรลเลอร์และอินเทอร์เน็ตสรรพสิ่ง (Microcontroller and Internet of Things)
// หรี่ไฟ LED ด้วย analogWrite() แบบ Fade (PWM)
// ที่มา: ภาคทฤษฎี — ตัวอย่างโค้ดจากหัวข้อ: 5.4 การสั่งงานแอนะล็อกจำลอง: `analogWrite()`
// ==================================================================

const int ledPin = 9; // ต้องใช้ขาที่มีตัวหนอน ~ เช่น ขา 9

void setup() {
  pinMode(ledPin, OUTPUT);
}

void loop() {
  // ลูปค่อยๆ เพิ่มความสว่างจาก 0 ไปถึง 255
  for (int brightness = 0; brightness <= 255; brightness++) {
    analogWrite(ledPin, brightness);
    delay(10); // หน่วงเวลาให้ตาเรามองเห็นการเปลี่ยนแปลง
  }

  // ลูปค่อยๆ ลดความสว่างจาก 255 ลงมาเหลือ 0
  for (int brightness = 255; brightness >= 0; brightness--) {
    analogWrite(ledPin, brightness);
    delay(10);
  }
}
