// ==================================================================
// รายวิชา 30-407-241-431 ไมโครคอนโทรลเลอร์และอินเทอร์เน็ตสรรพสิ่ง (Microcontroller and Internet of Things)
// สะพาน Serial↔ESP-01: พิมพ์คำสั่ง AT จาก Serial Monitor
// ที่มา: ภาคทฤษฎี — ตัวอย่างโค้ดจากหัวข้อ: 9.5 พูดคุยกับ ESP-01 ด้วย AT Commands
// ==================================================================

#include <SoftwareSerial.h>

SoftwareSerial esp(4, 5);   // RX = ขา 4 (ต่อ TX ของ ESP) · TX = ขา 5 (ต่อ RX ผ่าน 1k/2k)

void setup() {
  Serial.begin(9600);       // คุยกับคอม
  esp.begin(9600);          // คุยกับ ESP (หลังตั้ง UART_DEF แล้ว)
  Serial.println("้การเชื่อมต่อพร้อม — พิมพ์คำสั่ง AT ได้เลย");
}

void loop() {
  if (esp.available())  Serial.write(esp.read());   // ESP → คอม
  if (Serial.available()) esp.write(Serial.read()); // คอม → ESP
}
