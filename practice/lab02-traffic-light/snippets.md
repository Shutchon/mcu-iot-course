# ตัวอย่างโค้ดย่อยจากใบงาน LAB-02

> ชิ้นส่วนโค้ดประกอบการอ่านจากหนังสือ (ไม่ใช่โปรแกรมเต็มที่อัปโหลดได้) — โปรแกรมที่คอมไพล์และอัปโหลดได้อยู่ในโฟลเดอร์ sketch ข้างกัน

## **ขั้นที่ 2 — เขียนใหม่เป็นสเตต + millis** *(โค้ดเติมช่องว่าง — ให้ผู้เรียนเติมเองตามใบงาน)*

```cpp
// LAB-02 ขั้นที่ 2: โครงสเตต — ผู้เรียนเติมโค้ดในแต่ละสเตต
int state = 0;
unsigned long stateStart = 0;
const unsigned long DURATION[] = {5000, 2000, 4000, 1000};  // ตามสเตต 0-3

void enterState(int s) {
  state = s;
  stateStart = millis();
  // เขียนคำสั่งไฟทุกดวงให้ตรงกับสเตต s ที่นี่ (ดูตาราง L2.3)
  ______
}

void setup() {
  pinMode(R_ROAD, OUTPUT); pinMode(Y_ROAD, OUTPUT); pinMode(G_ROAD, OUTPUT);
  pinMode(R_WALK, OUTPUT); pinMode(G_WALK, OUTPUT);
  enterState(0);
}

void loop() {
  if (millis() - stateStart >= DURATION[state]) {
    enterState((state + 1) % 4);   // ไปสเตตถัดไป วนกลับ 0 อัตโนมัติ
  }
  // สเตต 3: ไฟแดงคนข้ามกะพริกทุกครึ่งวินาที (ใช้ millis กะพริบ ห้าม delay)
  ______
}
```

