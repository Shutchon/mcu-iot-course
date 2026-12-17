// ==================================================================
// รายวิชา 30-407-241-432 การฝึกปฏิบัติการไมโครคอนโทรลเลอร์และอินเทอร์เน็ตสรรพสิ่ง (Practice of Microcontroller and Internet of Things)
// เฉลยขั้นที่ 3-4: สถานีคลาวด์ส่ง 3 field ทุก 16 วินาที (ESP-01 + DHT11 + LDR)
// ที่มา: ภาคปฏิบัติ — **แนวโครงโค้ดเต็ม (ขั้นที่ 3-4):**
// ==================================================================

#include <SoftwareSerial.h>
#include <DHT.h>

SoftwareSerial esp(4, 5);       // RX, TX (ตามบท 9)
DHT dht(2, DHT11);
const int LDR = A1;

unsigned long lastUpload = 0;

String sendAT(String cmd, int waitMs) {
  while (esp.available()) esp.read();       // ล้างค้างเก่า
  esp.println(cmd);
  unsigned long t = millis();
  String resp = "";
  while (millis() - t < waitMs) {
    while (esp.available()) resp += (char)esp.read();
  }
  return resp;
}

void uploadData(float t, float h, int light) {
  String request = "GET /update?api_key=คีย์ของคุณ"
                   + "&field1=" + String(t)
                   + "&field2=" + String(h)
                   + "&field3=" + String(light)
                   + " HTTP/1.1\r\nHost: api.thingspeak.com\r\n\r\n";
  sendAT("AT+CIPSTART=\"TCP\",\"api.thingspeak.com\",80", 4000);
  sendAT("AT+CIPSEND=" + String(request.length()), 500);
  esp.print(request);
  delay(2000);                 // รอคำตอบสั้นๆ เฉพาะช่วงส่ง (ตามบท 10)
  sendAT("AT+CIPCLOSE", 1000);
}

void setup() {
  Serial.begin(9600);
  esp.begin(9600);
  dht.begin();
  sendAT("AT", 1000);
  sendAT("AT+CWJAP=\"ชื่อWiFi\",\"รหัสWiFi\"", 8000);
}

void loop() {
  int light = analogRead(LDR);

  // พิมพ์ LDR ทุก 500 ms — พิสูจน์ว่า loop ไม่หยุด
  static unsigned long lastPrint = 0;
  if (millis() - lastPrint >= 500) {
    lastPrint = millis();
    Serial.print("LDR: "); Serial.println(light);
  }

  // งานส่งทุก 16 วินาที (เพดานฟรี 15 วิ + เผื่อขอบ)
  if (millis() - lastUpload >= 16000) {
    lastUpload = millis();
    float t = dht.readTemperature();
    float h = dht.readHumidity();
    if (!isnan(t) && !isnan(h)) {
      uploadData(t, h, light);
    }
  }
}
