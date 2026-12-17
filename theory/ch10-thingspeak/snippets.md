# ตัวอย่างโค้ดย่อยจากบทที่ 10

> ชิ้นส่วนโค้ดประกอบการอ่านจากหนังสือ (ไม่ใช่โปรแกรมเต็มที่อัปโหลดได้) — โปรแกรมที่คอมไพล์และอัปโหลดได้อยู่ในโฟลเดอร์ sketch ข้างกัน

## 10.1 ทบทวน Channel/Field + ส่งหลายค่าพร้อมกัน

```cpp
float t = 30.5;   // สมมติค่าจาก DHT11 (บทที่ 7)
float h = 62.0;
int   light = 540; // สมมติค่าจาก LDR ผ่าน analogRead

String request = "GET /update?api_key=คีย์ของคุณ"
               + "&field1=" + String(t)
               + "&field2=" + String(h)
               + "&field3=" + String(light)
               + " HTTP/1.1\r\nHost: api.thingspeak.com\r\n\r\n";

sendAT("AT+CIPSTART=\"TCP\",\"api.thingspeak.com\",80", 4000);
sendAT("AT+CIPSEND=" + String(request.length()), 500);
esp.print(request);
```

## 10.3 อ่านค่ากลับจาก Channel (Read)

```text
GET /channels/หมายเลขchannelของคุณ/fields/1/last
```

## 10.3 อ่านค่ากลับจาก Channel (Read)

```text
+IPD,58:2.50
```

## 10.3 อ่านค่ากลับจาก Channel (Read)

```cpp
String readField1() {
  sendAT("AT+CIPSTART=\"TCP\",\"api.thingspeak.com\",80", 4000);
  String cmd = "GET /channels/2856721/fields/1/last"
             + String(" HTTP/1.1\r\nHost: api.thingspeak.com\r\n\r\n");
  sendAT("AT+CIPSEND=" + String(cmd.length()), 500);
  esp.print(cmd);

  String response = "";
  unsigned long t = millis();
  while (millis() - t < 5000) {
    while (esp.available()) response += (char)esp.read();
  }
  sendAT("AT+CIPCLOSE", 1000);

  int start = response.indexOf(":");        // จุดสิ้นสุดหัว +IPD,58:
  if (start > 0) {
    return response.substring(start + 1);  // "2.50" + หางข้อมูล
  }
  return "";
}
```

