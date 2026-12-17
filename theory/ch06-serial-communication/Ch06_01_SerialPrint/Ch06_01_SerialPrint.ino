// ==================================================================
// รายวิชา 30-407-241-431 ไมโครคอนโทรลเลอร์และอินเทอร์เน็ตสรรพสิ่ง (Microcontroller and Internet of Things)
// ส่งค่าออกทาง Serial ด้วย Serial.begin() และ Serial.print()
// ที่มา: ภาคทฤษฎี — ตัวอย่างโค้ดจากหัวข้อ: 6.2 การตั้งค่า Baud rate และการส่งค่า: `Serial.begin()` และ `Serial.print()`
// ==================================================================

void setup() {
  Serial.begin(9600);   // ต้องตรงกับที่ตั้งใน Serial Monitor
}

void loop() {
  int sensorValue = analogRead(A0);        // อ่านค่าวอลลุ่ม (0-1023)

  Serial.print("ค่าที่อ่านได้: ");
  Serial.print(sensorValue);               // พิมพ์ค่าตัวแปร
  Serial.println(" หน่วย");                // ปิดท้ายบรรทัดนี้

  delay(500);                              // พิมพ์ทุก 500 ms
}
