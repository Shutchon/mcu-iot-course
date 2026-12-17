// ==================================================================
// รายวิชา 30-407-241-432 การฝึกปฏิบัติการไมโครคอนโทรลเลอร์และอินเทอร์เน็ตสรรพสิ่ง (Practice of Microcontroller and Internet of Things)
// เฉลย: สั่งรีเลย์ทางไกล + ส่งสถานะจริงกลับ field5
// ที่มา: ภาคปฏิบัติ — เฉลยและแนวคำตอบ
// ==================================================================

#include <SoftwareSerial.h>

SoftwareSerial esp(4, 5);
const int RELAY = 7, LED = 13;
const String CHANNEL = "เลขchannelของคุณ";

int lastCmd = -1;                 // คำสั่งล่าสุดที่ประมวลแล้ว (กันสั่งซ้ำ)
unsigned long lastPoll = 0;

String sendAT(String cmd, int waitMs) {
  while (esp.available()) esp.read();
  esp.println(cmd);
  unsigned long t = millis();
  String resp = "";
  while (millis() - t < waitMs) {
    while (esp.available()) resp += (char)esp.read();
  }
  return resp;
}

String httpGet(String path) {     // เปิด TCP ส่ง GET คืนคำตอบดิบ
  String req = "GET " + path + " HTTP/1.1\r\nHost: api.thingspeak.com\r\n\r\n";
  sendAT("AT+CIPSTART=\"TCP\",\"api.thingspeak.com\",80", 4000);
  sendAT("AT+CIPSEND=" + String(req.length()), 500);
  esp.print(req);
  delay(1500);
  String resp = sendAT("", 1500);
  sendAT("AT+CIPCLOSE", 1000);
  return resp;
}

void reportStatus(int st) {       // ส่งสถานะจริงขึ้น field5
  String body = String(st);
  String req = "GET /update?api_key=คีย์ของคุณ&field5=" + body
               + " HTTP/1.1\r\nHost: api.thingspeak.com\r\n\r\n";
  sendAT("AT+CIPSTART=\"TCP\",\"api.thingspeak.com\",80", 4000);
  sendAT("AT+CIPSEND=" + String(req.length()), 500);
  esp.print(req);
  delay(1000);
  sendAT("AT+CIPCLOSE", 1000);
}

void setup() {
  Serial.begin(9600);
  esp.begin(9600);
  pinMode(RELAY, OUTPUT);
  pinMode(LED, OUTPUT);
  sendAT("AT+CWJAP=\"ชื่อWiFi\",\"รหัสWiFi\"", 8000);
}

void loop() {
  if (millis() - lastPoll >= 5000) {
    lastPoll = millis();
    String resp = httpGet("/channels/" + CHANNEL + "/fields/4/last");

    int colon = resp.lastIndexOf(':');
    if (colon != -1) {
      int cmd = resp.substring(colon + 1).toInt();
      if (cmd != lastCmd && (cmd == 0 || cmd == 1)) {   // ค่าใหม่และถูกกติกา
        lastCmd = cmd;
        digitalWrite(RELAY, cmd);
        digitalWrite(LED, cmd);
        reportStatus(cmd);
        Serial.print("ทำคำสั่ง: "); Serial.println(cmd);
      }
    }
  }
}
