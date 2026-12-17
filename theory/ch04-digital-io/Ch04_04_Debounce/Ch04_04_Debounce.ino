// ==================================================================
// รายวิชา 30-407-241-431 ไมโครคอนโทรลเลอร์และอินเทอร์เน็ตสรรพสิ่ง (Microcontroller and Internet of Things)
// แก้ปัญหากระดอนของสวิตช์ (Debounce) ด้วย millis()
// ที่มา: ภาคทฤษฎี — ตัวอย่างโค้ดจากหัวข้อ: 4.5 ปัญหา Debounce ของสวิตช์และวิธีการแก้ไข
// ==================================================================

const int buttonPin = 2;   // ปุ่มกด (ต่อแบบ Pull-down ตามหัวข้อ 4.3)
const int ledPin = 8;      // LED + ตัวต้านทาน 220 Ω

void setup() {
  pinMode(buttonPin, INPUT);
  pinMode(ledPin, OUTPUT);
}
// (เพิ่มโดยผู้จัด repo เพื่อให้คอมไพล์และทำงานได้ — โค้ดต้นฉบับในหนังสือไม่มีส่วนนี้)

int buttonState;
int lastButtonState = LOW; // เก็บสถานะก่อนหน้า
unsigned long lastDebounceTime = 0;  
long debounceDelay = 50; // รอ 50 มิลลิวินาทีให้การกระดอนสงบลง

void loop() {
  int reading = digitalRead(buttonPin);

  // ถ้าสถานะเปลี่ยนไปจากรอบที่แล้ว (เริ่มมีการขยับของปุ่ม)
  if (reading != lastButtonState) {
    lastDebounceTime = millis(); // จดจำเวลาปัจจุบันไว้
  }

  // ถ้าระยะเวลาที่เปลี่ยนสถานะ ผ่านมานานกว่าเวลาหน่วง (เลยช่วงกระดอนมาแล้ว)
  if ((millis() - lastDebounceTime) > debounceDelay) {
    // ถ้าสถานะมันเปลี่ยนไปจากของจริงที่จำไว้
    if (reading != buttonState) {
      buttonState = reading; // อัปเดตสถานะจริง

      // ทำงานเฉพาะตอนที่กดปุ่มลง (HIGH - กรณีต่อแบบ Pull-down)
      if (buttonState == HIGH) {
        digitalWrite(ledPin, !digitalRead(ledPin)); // สลับสถานะไฟ (Toggle)
      }
    }
  }
  lastButtonState = reading; // บันทึกไว้เทียบในรอบถัดไป
}
