// ==================================================================
// รายวิชา 30-407-241-432 การฝึกปฏิบัติการไมโครคอนโทรลเลอร์และอินเทอร์เน็ตสรรพสิ่ง (Practice of Microcontroller and Internet of Things)
// เฉลย: โปรโตคอลคำสั่งครบชุด (LED ON/OFF/BLINK n/STATUS/HELP)
// ที่มา: ภาคปฏิบัติ — **โค้ดเต็ม (ขั้นที่ 4):**
// ==================================================================

// LAB-05 เฉลย: โปรโตคอลคำสั่งครบชุด
String line = "";

void setup() {
  Serial.begin(9600);
  pinMode(13, OUTPUT);
  Serial.println("พร้อมรับคำสั่ง (LED ON / LED OFF / BLINK n / STATUS / HELP)");
}

void processLine(String raw) {
  String cmd = raw;
  cmd.trim();
  cmd.toUpperCase();

  if (cmd == "LED ON") {
    digitalWrite(13, HIGH);
    Serial.println("OK: ไฟติด");
  } else if (cmd == "LED OFF") {
    digitalWrite(13, LOW);
    Serial.println("OK: ไฟดับ");
  } else if (cmd.startsWith("BLINK")) {
    int n = cmd.substring(6).toInt();
    if (n < 1 || n > 50) {                    // กันเลขบ้าๆ
      Serial.println("ERROR: จำนวนต้องอยู่ระหว่าง 1-50");
      return;
    }
    for (int i = 0; i < n; i++) {
      digitalWrite(13, HIGH); delay(200);
      digitalWrite(13, LOW);  delay(200);
    }
    Serial.print("OK: กะพริบ "); Serial.print(n); Serial.println(" ครั้ง");
  } else if (cmd.startsWith("STATUS")) {
    Serial.print("ไฟขา 13: ");
    Serial.println(digitalRead(13) == HIGH ? "ติด" : "ดับ");
  } else if (cmd.startsWith("HELP")) {
    Serial.println("LED ON / LED OFF — เปิด-ปิดไฟขา 13");
    Serial.println("BLINK n — กะพริบ n ครั้ง (1-50)");
    Serial.println("STATUS — ดูสถานะไฟ");
  } else {
    Serial.print("ERROR: ไม่รู้จักคำสั่ง \"");
    Serial.print(cmd);
    Serial.println("\" (พิมพ์ HELP ดูคำสั่งที่มี)");
  }
}

void loop() {
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n') {
      if (line.length() > 0) processLine(line);   // บรรทัดว่างไม่ต้องประมวล
      line = "";
    } else if (c != '\r') {
      line += c;
    }
  }
}
