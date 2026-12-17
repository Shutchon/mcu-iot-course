// ==================================================================
// รายวิชา 30-407-241-431 ไมโครคอนโทรลเลอร์และอินเทอร์เน็ตสรรพสิ่ง (Microcontroller and Internet of Things)
// ESP-01 เป็นเว็บเซิร์ฟเวอร์: เปิด-ปิด LED จากเบราว์เซอร์มือถือ
// ที่มา: ภาคทฤษฎี — ตัวอย่างโค้ดจากหัวข้อ: **ขั้นที่ 5 — ทดสอบออกโลกจริง:** `AT+PING="google.com"` → ได้ `+PING:` ตามด้วยเวลาตอบกลับ (มิลลิวินาที)
// ==================================================================

#include <SoftwareSerial.h>

SoftwareSerial esp(4, 5);
const int ledPin = 13;            // LED บนบอร์ด

void setup() {
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600);
  esp.begin(9600);

  // ตั้งค่า ESP ทีเดียว: เข้าโหมดลูกข่าย → เชื่อม WiFi → เปิดเซิร์ฟเวอร์
  esp.println("AT+CWMODE=1");
  delay(1000);
  esp.println("AT+CWJAP=\"ชื่อWiFiของคุณ\",\"รหัสผ่าน\"");
  delay(8000);                    // รอเชื่อมเครือข่าย
  esp.println("AT+CIPMUX=1");
  delay(1000);
  esp.println("AT+CIPSERVER=1,80");
  delay(1000);
  esp.println("AT+CIFSR");        // ดู IP แล้วจดไว้ใช้จากมือถือ
}

void loop() {
  if (esp.available()) {
    String request = esp.readString();    // อ่านคำขอที่ไหลเข้ามาทั้งก้อน

    if (request.indexOf("/on") > 0) {
      digitalWrite(ledPin, HIGH);
      reply("LED is ON");
    } else if (request.indexOf("/off") > 0) {
      digitalWrite(ledPin, LOW);
      reply("LED is OFF");
    }
  }
}

// ตอบข้อความสั้นๆ กลับไปให้เบราว์เซอร์ (ช่องเชื่อมต่อหมายเลข 0)
void reply(String message) {
  esp.print("AT+CIPSEND=0,");
  esp.println(message.length() + 2);   // เผื่อ \r\n ท้ายข้อความ (2 ตัวอักษร)
  delay(200);
  esp.println(message);
  delay(200);
  esp.println("AT+CIPCLOSE=0");
}
