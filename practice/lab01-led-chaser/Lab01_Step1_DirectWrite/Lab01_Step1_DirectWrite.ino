// ==================================================================
// รายวิชา 30-407-241-432 การฝึกปฏิบัติการไมโครคอนโทรลเลอร์และอินเทอร์เน็ตสรรพสิ่ง (Practice of Microcontroller and Internet of Things)
// ขั้นที่ 1: ไฟวิ่งแบบเขียนตรงทุกดวง (ยังไม่ใช้อาเรย์)
// ที่มา: ภาคปฏิบัติ — **ขั้นที่ 1 — เขียนแบบตรง (ไม่ใช้อาเรย์)**
// ==================================================================

// LAB-01 ขั้นที่ 1: ไฟวิ่งแบบเขียนตรงทุกดวง
void setup() {
  pinMode(3, OUTPUT);
  pinMode(4, OUTPUT);
  pinMode(5, OUTPUT);
  pinMode(6, OUTPUT);
  pinMode(7, OUTPUT);
}

void loop() {
  digitalWrite(3, HIGH); delay(200); digitalWrite(3, LOW);
  digitalWrite(4, HIGH); delay(200); digitalWrite(4, LOW);
  digitalWrite(5, HIGH); delay(200); digitalWrite(5, LOW);
  digitalWrite(6, HIGH); delay(200); digitalWrite(6, LOW);
  digitalWrite(7, HIGH); delay(200); digitalWrite(7, LOW);
}
