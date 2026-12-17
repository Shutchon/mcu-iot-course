// ==================================================================
// รายวิชา 30-407-241-432 การฝึกปฏิบัติการไมโครคอนโทรลเลอร์และอินเทอร์เน็ตสรรพสิ่ง (Practice of Microcontroller and Internet of Things)
// เฉลยขั้นที่ 3: interrupt + debounce ใน ISR + volatile
// ที่มา: ภาคปฏิบัติ — **โค้ดเต็ม (ขั้นที่ 3):**
// ==================================================================

volatile int count = 0;
volatile unsigned long lastISR = 0;
unsigned long lastPrint = 0;

void buttonISR() {
  if (millis() - lastISR > 150) {   // debounce แบบ interrupt
    count++;
    lastISR = millis();
  }
}

void setup() {
  Serial.begin(9600);
  pinMode(2, INPUT_PULLUP);
  pinMode(13, OUTPUT);
  attachInterrupt(digitalPinToInterrupt(2), buttonISR, FALLING);
}

void loop() {
  delay(1000);                      // งานหนักจำลอง — ปุ่มยังถูกจับอยู่ดี
  digitalWrite(13, (count % 2) == 1);

  if (millis() - lastPrint >= 5000) {
    lastPrint = millis();
    noInterrupts();                 // กันอ่านค่าโดนแก้กลางคัน (จุดเล็กๆ ที่เนี้ยบ)
    int c = count;
    interrupts();
    Serial.print("นับได้: ");
    Serial.println(c);
  }
}
