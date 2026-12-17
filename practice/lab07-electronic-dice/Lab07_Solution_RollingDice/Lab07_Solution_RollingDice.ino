// ==================================================================
// รายวิชา 30-407-241-432 การฝึกปฏิบัติการไมโครคอนโทรลเลอร์และอินเทอร์เน็ตสรรพสิ่ง (Practice of Microcontroller and Internet of Things)
// เฉลยขั้นที่ 3-4: ลูกเต๋าสุ่ม 1-6 พร้อมเอฟเฟกต์กลิ้ง
// ที่มา: ภาคปฏิบัติ — **โค้ดเต็ม (ขั้นที่ 3-4):**
// ==================================================================

// LAB-07 เฉลย: ลูกเต๋า 7-Segment พร้อมเอฟเฟกต์กลิ้ง
int segPin[7] = {2, 3, 4, 5, 6, 7, 8};          // a b c d e f g
const int BTN = 9;

byte digits[6] = {                               // เก็บเฉพาะ 1-6 ก็พอ
  0b0000110,  // 1
  0b1011011,  // 2
  0b1001111,  // 3
  0b1100110,  // 4
  0b1101101,  // 5
  0b1111101   // 6
};

bool lastBtn = HIGH;
unsigned long lastPress = 0;

void showDigit(int n) {
  for (int bit = 0; bit < 7; bit++) {
    digitalWrite(segPin[bit], (digits[n - 1] >> bit) & 1);
  }
}

void roll() {
  int delays[8] = {50, 60, 80, 110, 150, 210, 300, 420};
  for (int i = 0; i < 8; i++) {
    showDigit(random(1, 7));
    delay(delays[i]);
  }
  showDigit(random(1, 7));    // ผลลัพธ์สุดท้าย
}

void setup() {
  for (int i = 0; i < 7; i++) pinMode(segPin[i], OUTPUT);
  pinMode(BTN, INPUT_PULLUP);
  randomSeed(analogRead(A0)); // A0 ลอย = seed จากสัญญาณรบกวนธรรมชาติ
}

void loop() {
  bool b = digitalRead(BTN);
  if (b == LOW && lastBtn == HIGH && millis() - lastPress > 250) {
    lastPress = millis();
    roll();
  }
  lastBtn = b;
}
