# ตัวอย่างโค้ดย่อยจากใบงาน LAB-04

> ชิ้นส่วนโค้ดประกอบการอ่านจากหนังสือ (ไม่ใช่โปรแกรมเต็มที่อัปโหลดได้) — โปรแกรมที่คอมไพล์และอัปโหลดได้อยู่ในโฟลเดอร์ sketch ข้างกัน

## ความรู้นำ: โลกจริงไม่เคยนิ่ง

```cpp
// แนวคิด: อาเรย์วงกลม (circular buffer)
int readings[N];    // กล่องเก็บค่า N ตัวล่าสุด
int idx = 0;        // ตำแหน่งที่จะเขียนครั้งถัดไป
long sum = 0;       // ผลรวมสะสม (ใช้ long กันล้น)

// ทุกครั้งที่อ่านค่าใหม่:
sum -= readings[idx];        // ลบค่าเก่าที่จะโดนแทนที่ออก
readings[idx] = analogRead(A0);
sum += readings[idx];        // บวกค่าใหม่เข้าผลรวม
idx = (idx + 1) % N;         // วนตำแหน่งกลับต้นอาเรย์อัตโนมัติ
float avg = (float)sum / N;  // ค่าเฉลี่ย ไม่ต้องคำนวณใหม่ทั้งกล่อง
```

## **ขั้นที่ 2 — เพิ่มตัวกรอง N = 8** *(โค้ดเติมช่องว่าง — ให้ผู้เรียนเติมเองตามใบงาน)*

```cpp
const int N = 8;
int readings[N];
int idx = 0;
long sum = 0;

void setup() {
  Serial.begin(9600);
  for (int i = 0; i < N; i++) readings[i] = ______;   // เติมค่าเริ่มต้น = ค่าอ่านจริงครั้งแรก
}

void loop() {
  sum -= readings[idx];
  readings[idx] = ______;
  sum += readings[idx];
  idx = ______;

  Serial.print(analogRead(A0));      // เส้น 1: ค่าดิบ
  Serial.print(" ");
  Serial.println((float)sum / N);    // เส้น 2: ค่าเฉลี่ย
  delay(50);
}
```

## **ขั้นที่ 4 — ค่ากลาง 3 ค่า:**

```cpp
int median3(int a, int b, int c) {
  if (a > b) { int t = a; a = b; b = t; }
  if (b > c) { int t = b; b = c; c = t; }
  if (a > b) { int t = a; a = b; b = t; }
  return b;
}
// ใช้: int smoothed = median3(v1, v2, v3); เก็บ v1,v2,v3 เป็น 3 ค่าล่าสุดแบบเลื่อนทีละตัว
```

