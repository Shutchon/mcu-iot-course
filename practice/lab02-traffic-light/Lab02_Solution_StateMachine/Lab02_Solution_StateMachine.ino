// ==================================================================
// รายวิชา 30-407-241-432 การฝึกปฏิบัติการไมโครคอนโทรลเลอร์และอินเทอร์เน็ตสรรพสิ่ง (Practice of Microcontroller and Internet of Things)
// เฉลยขั้นที่ 2-3: ไฟจราจรแบบสเตต + ปุ่มข้ามถนน (non-blocking)
// ที่มา: ภาคปฏิบัติ — **โค้ดเต็มขั้นที่ 2-3 (พร้อมปุ่มข้ามถนน):**
// ==================================================================

// LAB-02 เฉลย: ไฟจราจรแบบสเตต + ปุ่มข้ามถนน
const int R_ROAD = 4, Y_ROAD = 7, G_ROAD = 8;
const int R_WALK = 12, G_WALK = 13;
const int BTN = 2;

int state = 0;
unsigned long stateStart = 0;
//            สเตต:  0    1    2    3    4(แดงสั้น)
unsigned long DUR[5] = {5000, 2000, 4000, 1000, 2000};
bool wantCross = false;

// ── debounce ปุ่ม ──
bool lastBtn = HIGH;
unsigned long lastDebounce = 0;

void enterState(int s) {
  state = s;
  stateStart = millis();
  digitalWrite(R_ROAD, s == 2 || s == 3 || s == 4);
  digitalWrite(Y_ROAD, s == 1);
  digitalWrite(G_ROAD, s == 0);
  digitalWrite(R_WALK, s != 2);
  digitalWrite(G_WALK, s == 2);
  if (s == 0) wantCross = false;          // เริ่มรอบใหม่ ล้างคำขอ
}

void setup() {
  pinMode(R_ROAD, OUTPUT); pinMode(Y_ROAD, OUTPUT); pinMode(G_ROAD, OUTPUT);
  pinMode(R_WALK, OUTPUT); pinMode(G_WALK, OUTPUT);
  pinMode(BTN, INPUT_PULLUP);
  enterState(0);
}

void loop() {
  // ตรวจปุ่ม (debounce)
  bool b = digitalRead(BTN);
  if (b == LOW && lastBtn == HIGH && millis() - lastDebounce > 100) {
    wantCross = true;
    lastDebounce = millis();
  }
  lastBtn = b;

  // สเตต 3: แดงคนข้ามกะพริบ
  if (state == 3) digitalWrite(R_WALK, (millis() / 500) % 2);

  // ครบเวลา → ย้ายสเตต
  unsigned long dur = DUR[state];
  if (state == 2 && wantCross) dur = 6000;   // มีคนขอข้าม → ต่อเวลาเขียวคนข้าม
  if (millis() - stateStart >= dur) {
    if (state == 1 && !wantCross) enterState(4);    // ไม่มีคนกด แดงสั้นแล้วไปต่อ
    else                          enterState((state + 1) % 4);
  }
}
