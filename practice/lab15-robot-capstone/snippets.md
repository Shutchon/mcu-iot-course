# ตัวอย่างโค้ดย่อยจากใบงาน LAB-15

> ชิ้นส่วนโค้ดประกอบการอ่านจากหนังสือ (ไม่ใช่โปรแกรมเต็มที่อัปโหลดได้) — โปรแกรมที่คอมไพล์และอัปโหลดได้อยู่ในโฟลเดอร์ sketch ข้างกัน

## **ขั้นที่ 1 — ตัวนับใน RAM** *(โค้ดเติมช่องว่าง — ให้ผู้เรียนเติมเองตามใบงาน)*

```cpp
// ในกิ่งตัดสินใจของ loop บทที่ 12:
if (left > right && left > SAFE_DISTANCE) {
  turnLeft();  delay(400);
  statLeft++;                    // ______ เติมตัวนับที่ขาดในกิ่งอื่นให้ครบ
} else if (right > SAFE_DISTANCE) {
  turnRight(); delay(400);
  ______
} else {
  backward(180); delay(500);
  turnRight();  delay(800);
  ______
}
```

## **ขั้นที่ 3 — โปรโตคอลรายงาน**

```text
===== รายงานการสำรวจ =====
เลี้ยวซ้าย   : 14 ครั้ง
เลี้ยวขวา    : 6 ครั้ง
ถอยหลัง     : 2 ครั้ง
ระยะทาง     : 8.4 เมตร
เวลาเดินเครื่อง: 215 วินาที
================================
```

## เฉลยและแนวคำตอบ

```cpp
#include <EEPROM.h>

// ── สถิติใน RAM ──
int statL = 0, statR = 0, statB = 0;
unsigned long forwardMs = 0, bootMs = 0;
const float SPEED_CM_S = 25.0;        // วัดจริงจากตาราง L15.1
unsigned long lastFlush = 0;
String cmd = "";

void saveStats() {
  EEPROM.put(100, statL);
  EEPROM.put(102, statR);
  EEPROM.put(104, statB);
  EEPROM.put(106, (int)(forwardMs / 1000 * SPEED_CM_S));   // ระยะเป็นซม.
  EEPROM.put(108, (int)(millis() / 1000));
  EEPROM.put(110, (byte)15);
}

void loadStats() {
  if (EEPROM.read(110) != 15) {       // ครั้งแรก — เริ่มศูนย์
    statL = statR = statB = 0; forwardMs = 0;
    saveStats();
    return;
  }
  int dist;
  EEPROM.get(100, statL); EEPROM.get(102, statR); EEPROM.get(104, statB);
  EEPROM.get(106, dist);  EEPROM.get(108, bootMs);
  // ต่อเวลาเดินเครื่องรวมจากที่เคยบันทึก (สถิติอื่นสะสมต่อจากค่าเดิม)
}

void report() {
  Serial.println("===== รายงานการสำรวจ =====");
  Serial.print("เลี้ยวซ้าย    : "); Serial.print(statL); Serial.println(" ครั้ง");
  Serial.print("เลี้ยวขวา    : "); Serial.print(statR); Serial.println(" ครั้ง");
  Serial.print("ถอยหลัง     : "); Serial.print(statB); Serial.println(" ครั้ง");
  Serial.print("ระยะทาง      : ");
  Serial.print(forwardMs / 1000.0 * SPEED_CM_S / 100.0, 1);
  Serial.println(" เมตร");
  Serial.print("เวลาเดินเครื่องรวม: ");
  Serial.print(bootMs + millis() / 1000);
  Serial.println(" วินาที");
  Serial.println("=========================");
}
```

