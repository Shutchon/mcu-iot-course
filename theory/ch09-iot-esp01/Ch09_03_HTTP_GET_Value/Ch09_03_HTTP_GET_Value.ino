// ==================================================================
// รายวิชา 30-407-241-431 ไมโครคอนโทรลเลอร์และอินเทอร์เน็ตสรรพสิ่ง (Microcontroller and Internet of Things)
// ส่งค่าออกอินเทอร์เน็ตจริง: คำขอ HTTP GET พร้อมค่าจาก potentiometer
// ที่มา: ภาคทฤษฎี — ตัวอย่างโค้ดจากหัวข้อ: **ขั้นที่ 5 — ทดสอบออกโลกจริง:** `AT+PING="google.com"` → ได้ `+PING:` ตามด้วยเวลาตอบกลับ (มิลลิวินาที)
// ==================================================================

#include <SoftwareSerial.h>

SoftwareSerial esp(4, 5);
const int potPin = A0;           // ตัววอลลุ่ม

void setup() {
  Serial.begin(9600);
  esp.begin(9600);

  sendAT("AT+CWMODE=1", 2000);
  sendAT("AT+CWJAP=\"ชื่อWiFiของคุณ\",\"รหัสผ่าน\"", 8000);
}

void loop() {
  int value = analogRead(potPin);      // ค่าที่จะส่งออกโลก

  // 1) โทรหาเว็บเซิร์ฟเวอร์
  sendAT("AT+CIPSTART=\"TCP\",\"httpbin.org\",80", 4000);

  // 2) ประกอบคำขอ GET โดยแนบค่าของเราเข้าไปใน URL
  String request = "GET /get?value=" + String(value) + " HTTP/1.1\r\nHost: httpbin.org\r\n\r\n";

  // 3) ประกาศความยาว — ครั้งนี้ \r\n ฝังอยู่ในข้อความแล้ว นับรวมได้เลย
  sendAT("AT+CIPSEND=" + String(request.length()), 500);

  // 4) ยิงคำขอออกไป
  esp.print(request);

  // 5) รออ่านคำตอบที่ไหลกลับมา (ค่าของเราจะโผล่ในนั้น)
  unsigned long t = millis();
  while (millis() - t < 5000) {
    if (esp.available()) Serial.write(esp.read());
  }

  sendAT("AT+CIPCLOSE", 2000);
  delay(15000);         // ส่งราวทุก 20 วินาทีต่อรอบ
}

// ควีนของเล่มนี้: ส่งคำสั่ง AT แล้ว "รอฟัง" คำตอบตามเวลาที่กำหนด
// พร้อมพิมพ์ทุกอย่างที่ ESP ตอบกลับขึ้นจอคอมให้เราดูแบบสดๆ
void sendAT(String cmd, unsigned long timeout) {
  esp.println(cmd);
  unsigned long t = millis();
  while (millis() - t < timeout) {
    if (esp.available()) Serial.write(esp.read());
  }
  Serial.println();     // เว้นบรรทัดจบคำสั่ง
}
