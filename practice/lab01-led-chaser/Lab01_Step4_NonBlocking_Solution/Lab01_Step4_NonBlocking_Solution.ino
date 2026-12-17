// ==================================================================
// รายวิชา 30-407-241-432 การฝึกปฏิบัติการไมโครคอนโทรลเลอร์และอินเทอร์เน็ตสรรพสิ่ง (Practice of Microcontroller and Internet of Things)
// เฉลยขั้นที่ 4 (โจทย์ท้าทาย): ไฟวิ่งไม่มี delay ด้วย millis()
// ที่มา: ภาคปฏิบัติ — **ขั้นที่ 4 — โค้ด non-blocking เต็ม:**
// ==================================================================

// LAB-01 เฉลยขั้นที่ 4: ไฟวิ่งไม่มี delay
int pins[5] = {3, 4, 5, 6, 7};
int current = 0;                    // index ของไฟดวงที่กำลังติด
unsigned long lastChange = 0;       // เวลาที่เปลี่ยนไฟครั้งล่าสุด

void setup() {
  for (int i = 0; i < 5; i++) pinMode(pins[i], OUTPUT);
}

void loop() {
  if (millis() - lastChange >= 200) {
    lastChange = millis();
    digitalWrite(pins[current], LOW);          // ดับดวงเดิม
    current = (current + 1) % 5;               // ไปดวงถัดไป (วนกลับ 0 อัตโนมัติ)
    digitalWrite(pins[current], HIGH);         // ติดดวงใหม่
  }
  // พื้นที่ว่างนี้คือ "ชีวิต" ของ loop — ใส่งานอื่นได้เต็มที่
}
