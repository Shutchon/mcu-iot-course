# ตัวอย่างโค้ดย่อยจากใบงาน LAB-10

> ชิ้นส่วนโค้ดประกอบการอ่านจากหนังสือ (ไม่ใช่โปรแกรมเต็มที่อัปโหลดได้) — โปรแกรมที่คอมไพล์และอัปโหลดได้อยู่ในโฟลเดอร์ sketch ข้างกัน

## ความรู้นำ: เมื่อ loop กำลังยุ่ง ใครจะเฝ้าปุ่ม

```cpp
volatile int count = 0;                 // ตัวแปรที่ ISR แตะ ต้องมี volatile

void buttonISR() {                      // Interrupt Service Routine
  count++;                              // สั้นที่สุด — แค่นับ
}

void setup() {
  pinMode(2, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(2), buttonISR, FALLING);
  //                                          ^ เรียก ISR เมื่อสัญญาณไหลจาก HIGH ลง LOW (กด)
}
```

