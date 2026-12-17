# ตัวอย่างโค้ดย่อยจากใบงาน LAB-05

> ชิ้นส่วนโค้ดประกอบการอ่านจากหนังสือ (ไม่ใช่โปรแกรมเต็มที่อัปโหลดได้) — โปรแกรมที่คอมไพล์และอัปโหลดได้อยู่ในโฟลเดอร์ sketch ข้างกัน

## ความรู้นำ: จากตัวอักษรเดี่ยว สู่คำสั่งเต็มรูปแบบ

```text
LED ON          → เปิดไฟ
LED OFF         → ปิดไฟ
BLINK 5         → กะพริบ 5 ครั้ง
STATUS          → รายงานสถานะไฟปัจจุบัน
```

## ความรู้นำ: จากตัวอักษรเดี่ยว สู่คำสั่งเต็มรูปแบบ

```cpp
String line = "";
while (Serial.available()) {
  char c = Serial.read();
    if (c == '\n') { processLine(line); line = ""; }   // ครบบรรทัด → ส่งไปประมวล แล้วล้างรอบใหม่
  else if (c != '\r') line += c;    // ตัด \r ที่ Windows แนบมา
}
```

## **ขั้นที่ 2 — เพิ่มคำสั่ง LED ON / LED OFF** *(โค้ดเติมช่องว่าง — ให้ผู้เรียนเติมเองตามใบงาน)*

```cpp
void processLine(String raw) {
  String cmd = raw;
  cmd.trim();                  // ตัดช่องว่างหัว-ท้าย
  cmd.toUpperCase();           // ตัวพิมพ์เล็ก-ใหญ่ให้เท่ากันทุกครั้ง

  if (cmd == "LED ON") {
    digitalWrite(13, HIGH);
    Serial.println("OK: ไฟติด");
  }
  ______ if (cmd == "LED OFF") {   // เติมคีย์เวิร์ดที่ขาดลงในช่องว่าง
    digitalWrite(13, LOW);
    Serial.println("OK: ไฟดับ");
  }
}
```

## **ขั้นที่ 3 — คำสั่งมีพารามิเตอร์: BLINK n**

```cpp
if (cmd.startsWith("BLINK")) {
  int n = cmd.substring(6).toInt();   // ตัดข้อความหลังคำ BLINK+ช่องว่าง
  for (int i = 0; i < n; i++) {
    digitalWrite(13, HIGH); delay(200);
    digitalWrite(13, LOW);  delay(200);
  }
  Serial.print("OK: กะพริบ "); Serial.print(n); Serial.println(" ครั้ง");
}
```

