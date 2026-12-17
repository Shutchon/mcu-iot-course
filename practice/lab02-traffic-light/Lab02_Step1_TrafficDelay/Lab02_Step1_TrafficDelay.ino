// ==================================================================
// รายวิชา 30-407-241-432 การฝึกปฏิบัติการไมโครคอนโทรลเลอร์และอินเทอร์เน็ตสรรพสิ่ง (Practice of Microcontroller and Internet of Things)
// ขั้นที่ 1: ไฟจราจรแบบ delay — เห็นปัญหาปุ่มถูกมองข้าม
// ที่มา: ภาคปฏิบัติ — **ขั้นที่ 1 — ไฟจราจรแบบ delay (เจอปัญหากับตา)**
// ==================================================================

// LAB-02 ขั้นที่ 1: ไฟจราจรแบบ delay — ยังไม่มีปุ่ม
const int R_ROAD = 4, Y_ROAD = 7, G_ROAD = 8;
const int R_WALK = 12, G_WALK = 13;

void setup() {
  pinMode(R_ROAD, OUTPUT); pinMode(Y_ROAD, OUTPUT); pinMode(G_ROAD, OUTPUT);
  pinMode(R_WALK, OUTPUT); pinMode(G_WALK, OUTPUT);
}

void loop() {
  digitalWrite(G_ROAD, HIGH); digitalWrite(R_WALK, HIGH);   // รถไป คนหยุด
  delay(5000);
  digitalWrite(G_ROAD, LOW);  digitalWrite(Y_ROAD, HIGH);   // เตือน
  delay(2000);
  digitalWrite(Y_ROAD, LOW);  digitalWrite(R_ROAD, HIGH);   // รถหยุด
  delay(6000);
  digitalWrite(R_ROAD, LOW);
}
