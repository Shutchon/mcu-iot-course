# ตัวอย่างโค้ดย่อยจากบทที่ 8

> ชิ้นส่วนโค้ดประกอบการอ่านจากหนังสือ (ไม่ใช่โปรแกรมเต็มที่อัปโหลดได้) — โปรแกรมที่คอมไพล์และอัปโหลดได้อยู่ในโฟลเดอร์ sketch ข้างกัน

## 8.1 เซอร์โวมอเตอร์ (Servo Motor) และไลบรารี Servo.h

```cpp
int angle = map(analogRead(A0), 0, 1023, 0, 180);
myServo.write(angle);
```

## 8.6 จอแสดงผล LCD 16×2 ผ่าน I2C

```cpp
void loop() {
  int speed = map(analogRead(A0), 0, 1023, 0, 255);

  lcd.setCursor(0, 1);        // แถวล่าง
  lcd.print("Speed: ");
  lcd.print(speed);
  lcd.print("   ");           // เว้นวรรคเช็ดตัวเลขหลักสุดท้ายที่ค้างตอนค่าสั้นลง

  delay(200);
}
```

