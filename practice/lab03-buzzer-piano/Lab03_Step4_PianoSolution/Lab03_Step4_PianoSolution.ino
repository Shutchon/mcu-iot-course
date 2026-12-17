// ==================================================================
// รายวิชา 30-407-241-432 การฝึกปฏิบัติการไมโครคอนโทรลเลอร์และอินเทอร์เน็ตสรรพสิ่ง (Practice of Microcontroller and Internet of Things)
// เฉลยขั้นที่ 4: เปียโนปุ่มกดเล่นโน้ตถัดไปวนรอบ
// ที่มา: ภาคปฏิบัติ — **ขั้นที่ 4 — เปียโนปุ่มกด:**
// ==================================================================

const int BUZZER = 8, BTN = 2;
int notes[8] = {262, 294, 330, 349, 392, 440, 494, 523};
int nextNote = 0;
bool lastBtn = HIGH;
unsigned long lastPress = 0;

void setup() {
  pinMode(BUZZER, OUTPUT);
  pinMode(BTN, INPUT_PULLUP);
}

void loop() {
  bool b = digitalRead(BTN);
  if (b == LOW && lastBtn == HIGH && millis() - lastPress > 150) {
    lastPress = millis();
    tone(BUZZER, notes[nextNote], 400);   // เล่นโน้ตถัดไป 400 ms แล้วเงียบเอง
    nextNote = (nextNote + 1) % 8;        // วนกลับต้นอาเรย์อัตโนมัติ
  }
  lastBtn = b;
}
