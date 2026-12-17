// ==================================================================
// รายวิชา 30-407-241-432 การฝึกปฏิบัติการไมโครคอนโทรลเลอร์และอินเทอร์เน็ตสรรพสิ่ง (Practice of Microcontroller and Internet of Things)
// ขั้นที่ 1: ไล่ไฟ segment a-g ทีละดวงเพื่อรู้จักจอ
// ที่มา: ภาคปฏิบัติ — **ขั้นที่ 1 — ไล่ segment ทีละดวง (รู้จักจอของเรา)**
// ==================================================================

// LAB-07 ขั้นที่ 1: ไล่ไฟทีละ segment
int segPin[7] = {2, 3, 4, 5, 6, 7, 8};   // a b c d e f g

void setup() {
  for (int i = 0; i < 7; i++) pinMode(segPin[i], OUTPUT);
}

void loop() {
  for (int i = 0; i < 7; i++) {
    digitalWrite(segPin[i], HIGH);
    delay(400);
    digitalWrite(segPin[i], LOW);
  }
}
