// ==================================================================
// รายวิชา 30-407-241-432 การฝึกปฏิบัติการไมโครคอนโทรลเลอร์และอินเทอร์เน็ตสรรพสิ่ง (Practice of Microcontroller and Internet of Things)
// เฉลย: ไฟอัตโนมัติ LDR + รีเลย์ (hysteresis + ค่าเฉลี่ย + หน่วง 2 วินาที)
// ที่มา: ภาคปฏิบัติ — **โค้ดเต็ม (hysteresis + ค่าเฉลี่ย + หน่วง 2 วินาที):**
// ==================================================================

const int RELAY = 7;
const int DARK = 300, BRIGHT = 400;
const unsigned long CONFIRM_MS = 2000;   // ต้องเกินเกณฑ์ต่อเนื่องก่อนสั่ง

// ค่าเฉลี่ยเคลื่อนที่ (จาก LAB-04)
const int N = 8;
int readings[N];
int idx = 0;
long sum = 0;

unsigned long darkSince = 0;             // เริ่มมืดเมื่อไหร่ (0 = ยังไม่มืด)
bool lightOn = false;

void setup() {
  pinMode(RELAY, OUTPUT);
  Serial.begin(9600);
  int first = analogRead(A0);
  for (int i = 0; i < N; i++) readings[i] = first;
  sum = (long)first * N;
}

void loop() {
  sum -= readings[idx];
  readings[idx] = analogRead(A0);
  sum += readings[idx];
  idx = (idx + 1) % N;
  float light = (float)sum / N;

  if (light < DARK) {
    if (darkSince == 0) darkSince = millis();          // เริ่มจับเวลามืด
    if (millis() - darkSince >= CONFIRM_MS && !lightOn) {
      lightOn = true;
      digitalWrite(RELAY, HIGH);
    }
  } else if (light > BRIGHT) {
    darkSince = 0;                                      // ออกจากโซนมืด รีเวลา
    if (lightOn) {
      lightOn = false;
      digitalWrite(RELAY, LOW);
    }
  }
  // โซน 300-400: ไม่แตะอะไรเลย — คงสถานะเดิม

  Serial.println(light);                                // ดูค่าผ่าน Plotter ได้
  delay(50);
}
