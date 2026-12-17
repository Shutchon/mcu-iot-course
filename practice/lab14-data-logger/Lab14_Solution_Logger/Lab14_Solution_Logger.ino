// ==================================================================
// รายวิชา 30-407-241-432 การฝึกปฏิบัติการไมโครคอนโทรลเลอร์และอินเทอร์เน็ตสรรพสิ่ง (Practice of Microcontroller and Internet of Things)
// เฉลยขั้นที่ 1-2: กล่องบันทึกอุณหภูมิลง EEPROM + DUMP/CLEAR/STATUS
// ที่มา: ภาคปฏิบัติ — เฉลยและแนวคำตอบ
// ==================================================================

#include <DHT.h>
#include <EEPROM.h>

DHT dht(2, DHT11);

int count = 0;                    // จำนวน record ปัจจุบัน
unsigned long lastRec = 0;
String line = "";

void loadHeader() {
  if (EEPROM.read(0) != 41) {     // แฟลชครั้งแรกของเวอร์ชันนี้
    EEPROM.write(0, 41);
    EEPROM.write(1, 0);
    EEPROM.put(2, (int)0);
  }
  count = EEPROM.read(1);
}

void recordValue(byte t2) {
  if (count >= 250) return;
  EEPROM.write(10 + count, t2);
  count++;
  EEPROM.write(1, count);
  int seq; EEPROM.get(2, seq);
  EEPROM.put(2, seq + 1);
  Serial.print("[REC "); Serial.print(count);
  Serial.print("] "); Serial.print(t2 / 2.0, 1);
  Serial.print("C -> addr "); Serial.println(10 + count - 1);
}

void dumpAll() {
  if (count == 0) { Serial.println("ยังไม่มีข้อมูล"); return; }
  int mn = 255, mx = 0; long sum = 0;
  for (int i = 0; i < count; i++) {
    byte v = EEPROM.read(10 + i);
    float c = v / 2.0;
    Serial.print(i + 1); Serial.print(") ");
    Serial.print(c, 1); Serial.println(" C");
    mn = min(mn, (int)v); mx = max(mx, (int)v); sum += v;
  }
  Serial.print("min="); Serial.print(mn / 2.0, 1);
  Serial.print(" max="); Serial.print(mx / 2.0, 1);
  Serial.print(" avg="); Serial.println((sum / count) / 2.0, 1);
}

void setup() {
  Serial.begin(9600);
  dht.begin();
  loadHeader();
  Serial.println("คำสั่ง: DUMP / CLEAR / STATUS");
}

void loop() {
  // ── parser จาก LAB-05 ──
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n') {
      line.trim(); line.toUpperCase();
      if      (line == "DUMP")   dumpAll();
      else if (line == "CLEAR") { EEPROM.write(1, 0); count = 0; Serial.println("OK: ล้างแล้ว"); }
      else if (line == "STATUS") {
        Serial.print("records: "); Serial.print(count);
        Serial.print(" / เหลืออีก "); Serial.print(250 - count); Serial.println(" ช่อง");
      }
      else if (line.length() > 0) Serial.println("ERROR: ไม่รู้จักคำสั่ง");
      line = "";
    } else if (c != '\r') line += c;
  }

  // ── บันทึกทุก 30 วินาที ──
  if (millis() - lastRec >= 30000 && count < 250) {
    lastRec = millis();
    float t = dht.readTemperature();
    if (!isnan(t)) {
      t = constrain(t, 0, 40);           // กันค่าหลุดเกินกรอบ 1 ไบต์
      recordValue(byte(round(t * 2)));
    }
  }
}
