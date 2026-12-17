// ==================================================================
// รายวิชา 30-407-241-431 ไมโครคอนโทรลเลอร์และอินเทอร์เน็ตสรรพสิ่ง (Microcontroller and Internet of Things)
// อ่านค่ากลับจาก ThingSpeak มาสั่งเปิด-ปิด LED ทางไกล
// ที่มา: ภาคทฤษฎี — ตัวอย่างโค้ดจากหัวข้อ: 10.4 สั่งควบคุมอุปกรณ์ทางไกลผ่านค่าใน Channel
// ==================================================================

#include <SoftwareSerial.h>

SoftwareSerial esp(4, 5);      // ESP-01 ต่อขา 4 (RX), 5 (TX) ตามบทที่ 9

// อ่านค่าล่าสุดของ field 4 กลับจาก ThingSpeak (ดัดแปลงจาก readField1() หัวข้อ 10.3)
String readField4() {
  sendAT("AT+CIPSTART=\"TCP\",\"api.thingspeak.com\",80", 4000);
  String cmd = "GET /channels/หมายเลขchannelของคุณ/fields/4/last"
             + String(" HTTP/1.1\r\nHost: api.thingspeak.com\r\n\r\n");
  sendAT("AT+CIPSEND=" + String(cmd.length()), 500);
  esp.print(cmd);

  String response = "";
  unsigned long t = millis();
  while (millis() - t < 5000) {
    while (esp.available()) response += (char)esp.read();
  }
  sendAT("AT+CIPCLOSE", 1000);

  int start = response.indexOf(":");        // จุดสิ้นสุดหัว +IPD
  if (start > 0) {
    return response.substring(start + 1);  // ค่า field + หางข้อมูล
  }
  return "";
}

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
  pinMode(ledPin, OUTPUT);
  sendAT("AT+CWMODE=1", 2000);
  sendAT("AT+CWJAP=\"ชื่อWiFiของคุณ\",\"รหัสผ่าน\"", 8000);
}
// (เพิ่มโดยผู้จัด repo เพื่อให้คอมไพล์และทำงานได้ — โค้ดต้นฉบับในหนังสือไม่มีส่วนนี้)

const int ledPin = 13;
unsigned long lastCheck = 0;

void loop() {
  if (millis() - lastCheck >= 2000) {    // ถามคลาวด์ทุก 2 วินาที
    lastCheck = millis();
    String cmd = readField4();
    float value = cmd.toFloat();

    if (value == 1) digitalWrite(ledPin, HIGH);
    if (value == 0) digitalWrite(ledPin, LOW);;
  }
}
