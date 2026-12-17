# ตัวอย่างโค้ดย่อยจากบทที่ 6

> ชิ้นส่วนโค้ดประกอบการอ่านจากหนังสือ (ไม่ใช่โปรแกรมเต็มที่อัปโหลดได้) — โปรแกรมที่คอมไพล์และอัปโหลดได้อยู่ในโฟลเดอร์ sketch ข้างกัน

## 6.5 เทคนิคการ Debugging โค้ดผ่าน Serial

```cpp
int buttonState = digitalRead(2);
Serial.print("buttonState = ");
Serial.println(buttonState);   // กดแล้วควรเป็น 1 ปล่อยควรเป็น 0
```

## 6.5 เทคนิคการ Debugging โค้ดผ่าน Serial

```cpp
if (score > 100) {
  Serial.println("ถึงด่านสุดท้ายแล้ว");   // ถ้าข้อความนี้ไม่ขึ้น = เงื่อนไขไม่เคยจริง
  startFinalLevel();
}
```

## 6.5 เทคนิคการ Debugging โค้ดผ่าน Serial

```cpp
unsigned long lastPrint = 0;

void loop() {
  int v = analogRead(A0);
  // ... โค้ดอื่นทำงานต่อเนื่องไม่ถูกหน่วง ...

  unsigned long now = millis();
  if (now - lastPrint >= 500) {   // พิมพ์เฉพาะทุก 500 ms
    Serial.println(v);
    lastPrint = now;
  }
}
```

## 6.6 Lab Exercise: ควบคุมบอร์ดผ่านคำสั่งใน Serial Monitor

```cpp
String cmd = "";
while (Serial.available() > 0) {
  cmd += (char)Serial.read();
}
cmd.trim();               // ตัด \n และช่องว่างท้ายข้อความทิ้ง

if (cmd == "on")  { digitalWrite(13, HIGH); Serial.println("รับทราบ: เปิดไฟ"); }
if (cmd == "off") { digitalWrite(13, LOW);  Serial.println("รับทราบ: ปิดไฟ"); }
```

