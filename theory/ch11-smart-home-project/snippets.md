# ตัวอย่างโค้ดย่อยจากบทที่ 11

> ชิ้นส่วนโค้ดประกอบการอ่านจากหนังสือ (ไม่ใช่โปรแกรมเต็มที่อัปโหลดได้) — โปรแกรมที่คอมไพล์และอัปโหลดได้อยู่ในโฟลเดอร์ sketch ข้างกัน

## 11.4 ส่งข้อมูลขึ้นแดชบอร์ด Smart Home

```cpp
void uploadToCloud() {
  sendAT("AT+CIPSTART=\"TCP\",\"api.thingspeak.com\",80", 4000);

  String request = "GET /update?api_key=คีย์ของคุณ"
                 + "&field1=" + String(temperature)
                 + "&field2=" + String(humidity)
                 + "&field3=" + String(lightLevel)
                 + "&field4=" + String(visitorCount)
                 + " HTTP/1.1\r\nHost: api.thingspeak.com\r\n\r\n";

  sendAT("AT+CIPSEND=" + String(request.length()), 500);
  esp.print(request);
  delay(3000);                    // รอ ThingSpeak ตอบ
  sendAT("AT+CIPCLOSE", 2000);
}
```

## 11.5 สั่งควบคุมอุปกรณ์ทางไกล + แสดงสถานะบน LCD

```cpp
int readLightCommand() {
  sendAT("AT+CIPSTART=\"TCP\",\"api.thingspeak.com\",80", 4000);

  String cmd = "GET /channels/หมายเลขchannelของคุณ/fields/5/last"
             + String(" HTTP/1.1\r\nHost: api.thingspeak.com\r\n\r\n");
  sendAT("AT+CIPSEND=" + String(cmd.length()), 500);
  esp.print(cmd);

  String response = "";
  unsigned long t = millis();
  while (millis() - t < 5000) {
    while (esp.available()) response += (char)esp.read();
  }
  sendAT("AT+CIPCLOSE", 1000);

  int start = response.indexOf(":");
  if (start > 0) return response.substring(start + 1).toInt();
  return lightCommand;   // อ่านไม่สำเร็จ = คงค่าเดิม (อย่าให้ไฟกระพริก!)
}
```

## 11.5 สั่งควบคุมอุปกรณ์ทางไกล + แสดงสถานะบน LCD

```cpp
void updateLCD() {
  lcd.setCursor(0, 0);
  lcd.print("T:");
  lcd.print(temperature, 0);      // 0 ตำแหน่งทศนิยม ประหยัดตัวอักษร
  lcd.print("C H:");
  lcd.print(humidity, 0);
  lcd.print("%  ");

  lcd.setCursor(0, 1);
  lcd.print("P:");
  lcd.print(visitorCount);
  lcd.print(" L:");
  lcd.print(lightLevel);
  lcd.print("  ");
}
```

