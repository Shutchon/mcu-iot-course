// ==================================================================
// รายวิชา 30-407-241-432 การฝึกปฏิบัติการไมโครคอนโทรลเลอร์และอินเทอร์เน็ตสรรพสิ่ง (Practice of Microcontroller and Internet of Things)
// ขั้นที่ 1: ประกอบบรรทัดจาก Serial แล้วสะท้อนกลับ
// ที่มา: ภาคปฏิบัติ — **ขั้นที่ 1 — ประกอบบรรทัดได้ (ยังไม่แปล)**
// ==================================================================

// LAB-05 ขั้นที่ 1: รับบรรทัดแล้วสะท้อนกลับ
String line = "";

void setup() {
  Serial.begin(9600);
  Serial.println("พิมพ์คำสั่งแล้วกด Enter");
}

void loop() {
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n') {
      Serial.print("ได้รับ: [");
      Serial.print(line);
      Serial.println("]");
      line = "";
    } else if (c != '\r') {
      line += c;
    }
  }
}
