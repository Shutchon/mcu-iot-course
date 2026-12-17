// ==================================================================
// รายวิชา 30-407-241-431 ไมโครคอนโทรลเลอร์และอินเทอร์เน็ตสรรพสิ่ง (Microcontroller and Internet of Things)
// เครื่องส่งข้อมูลแบบ non-blocking ด้วย millis() (ทุก 16 วินาที)
// ที่มา: ภาคทฤษฎี — ตัวอย่างโค้ดจากหัวข้อ: 10.2 สถานะเครื่องส่งแบบ non-blocking: แยกสองงานด้วย millis()
// ==================================================================

#include <SoftwareSerial.h>

SoftwareSerial esp(4, 5);      // ESP-01 ต่อขา 4 (RX), 5 (TX) ตามบทที่ 9
const int pirPin = 2;          // PIR ต่อขา 2
int visitorCount = 0;

// ส่งคำสั่ง AT แล้วรอฟังคำตอบตามเวลาที่กำหนด (ฟังก์ชันจากบทที่ 9)
void sendAT(String cmd, unsigned long timeout) {
  esp.println(cmd);
  unsigned long t = millis();
  while (millis() - t < timeout) {
    if (esp.available()) Serial.write(esp.read());
  }
  Serial.println();
}

void setup() {
  Serial.begin(9600);
  esp.begin(9600);
  pinMode(pirPin, INPUT);
  sendAT("AT+CWMODE=1", 2000);
  sendAT("AT+CWJAP=\"ชื่อWiFiของคุณ\",\"รหัสผ่าน\"", 8000);
}
// (เพิ่มโดยผู้จัด repo เพื่อให้คอมไพล์และทำงานได้ — โค้ดต้นฉบับในหนังสือไม่มีส่วนนี้)

unsigned long lastUpload = 0;

void loop() {
  // ── งานที่ 1: เฝ้าเซนเซอร์ตลอดเวลา (วิ่งเร็วมากทุกรอบ) ──
  if (digitalRead(pirPin) == HIGH) {
    visitorCount++;        // นับคนได้ทันทีที่เดินผ่าน
  }

  // ── งานที่ 2: ถามว่าครบเวลาส่งหรือยัง (ถามทุกรอบ ไม่เคยหยุดรอ) ──
  if (millis() - lastUpload >= 16000) {
    lastUpload = millis();
    uploadData();          // ใช้เวลาไม่กี่ ms แล้วกลับมาเฝ้าต่อ
  }
}

void uploadData() {
  String request = "GET /update?api_key=คีย์ของคุณ"
                 + "&field1=" + String(visitorCount)
                 + " HTTP/1.1\r\nHost: api.thingspeak.com\r\n\r\n";
  sendAT("AT+CIPSTART=\"TCP\",\"api.thingspeak.com\",80", 4000);
  sendAT("AT+CIPSEND=" + String(request.length()), 500);
  esp.print(request);
  delay(2000);            // รอคำตอบสั้นๆ เฉพาะช่วงส่ง
  sendAT("AT+CIPCLOSE", 1000);
}
