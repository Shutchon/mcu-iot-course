# ตัวอย่างโค้ดย่อยจากใบงาน LAB-01

> ชิ้นส่วนโค้ดประกอบการอ่านจากหนังสือ (ไม่ใช่โปรแกรมเต็มที่อัปโหลดได้) — โปรแกรมที่คอมไพล์และอัปโหลดได้อยู่ในโฟลเดอร์ sketch ข้างกัน

## ความรู้นำ: ทำไมต้องมีอาเรย์

```cpp
pinMode(3, OUTPUT);  pinMode(4, OUTPUT);  pinMode(5, OUTPUT);
pinMode(6, OUTPUT);  pinMode(7, OUTPUT);
// แล้วใน loop():
digitalWrite(3, HIGH); delay(200); digitalWrite(3, LOW);
digitalWrite(4, HIGH); delay(200); digitalWrite(4, LOW);
digitalWrite(5, HIGH); delay(200); digitalWrite(5, LOW);
digitalWrite(6, HIGH); delay(200); digitalWrite(6, LOW);
digitalWrite(7, HIGH); delay(200); digitalWrite(7, LOW);
```

## ความรู้นำ: ทำไมต้องมีอาเรย์

```cpp
int pins[5] = {3, 4, 5, 6, 7};   // ตู้ 5 ช่อง เก็บเลขขา LED
```

## ความรู้นำ: ทำไมต้องมีอาเรย์

```cpp
for (int i = 0; i < 5; i++) {
  digitalWrite(pins[i], HIGH);   // i วิ่ง 0→1→2→3→4 ครบทุกช่องพอดี
  delay(200);
  digitalWrite(pins[i], LOW);
}
```

## **ขั้นที่ 2 — ยุบโค้ดด้วยอาเรย์และ for** *(โค้ดเติมช่องว่าง — ให้ผู้เรียนเติมเองตามใบงาน)*

```cpp
// LAB-01 ขั้นที่ 2: ไฟวิ่งแบบอาเรย์
int pins[______] = {______, ______, ______, ______, ______};

void setup() {
  for (int i = 0; i < ______; i++) {
    pinMode(pins[i], OUTPUT);
  }
}

void loop() {
  for (int i = ______; i < 5; i++) {
    digitalWrite(pins[i], ______);
    delay(200);
    digitalWrite(pins[i], ______);
  }
}
```

## **ขั้นที่ 3 แพทเทิร์น A — วิ่งกลับ:**

```cpp
void loop() {
  for (int i = 0; i < 5; i++) {        // ไป: 0→4
    digitalWrite(pins[i], HIGH); delay(200); digitalWrite(pins[i], LOW);
  }
  for (int i = 3; i >= 0; i--) {       // กลับ: 3→0 (ไม่ซ้ำปลายทาง)
    digitalWrite(pins[i], HIGH); delay(200); digitalWrite(pins[i], LOW);
  }
}
```

