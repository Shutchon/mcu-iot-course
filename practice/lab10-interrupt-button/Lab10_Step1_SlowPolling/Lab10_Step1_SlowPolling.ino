// ==================================================================
// รายวิชา 30-407-241-432 การฝึกปฏิบัติการไมโครคอนโทรลเลอร์และอินเทอร์เน็ตสรรพสิ่ง (Practice of Microcontroller and Internet of Things)
// ขั้นที่ 1: polling ใน loop ที่ติดธุระ — เห็นเหตุการณ์ตกหล่น
// ที่มา: ภาคปฏิบัติ — **ขั้นที่ 1 — polling ที่ loop ยุ่ง (เจอปัญหาจริง)**
// ==================================================================

// LAB-10 ขั้นที่ 1: polling กับ loop ที่ติดธุระ
int count = 0;
bool lastBtn = HIGH;
unsigned long lastPrint = 0;

void setup() {
  Serial.begin(9600);
  pinMode(2, INPUT_PULLUP);
  pinMode(13, OUTPUT);
}

void loop() {
  // งานหนักจำลอง: หน่วง 1 วินาที (เช่นรอเครือข่าย/พิมพ์จอ)
  delay(1000);

  // ตรวจปุ่มแบบ polling จุดเดียว
  bool b = digitalRead(2);
  if (b == LOW && lastBtn == HIGH) {
    count++;
    digitalWrite(13, !digitalRead(13));
  }
  lastBtn = b;

  if (millis() - lastPrint >= 5000) {
    lastPrint = millis();
    Serial.print("นับได้: ");
    Serial.println(count);
  }
}
