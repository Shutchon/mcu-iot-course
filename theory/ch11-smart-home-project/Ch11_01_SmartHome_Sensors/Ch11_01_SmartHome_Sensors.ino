// ==================================================================
// รายวิชา 30-407-241-431 ไมโครคอนโทรลเลอร์และอินเทอร์เน็ตสรรพสิ่ง (Microcontroller and Internet of Things)
// โปรเจกต์ Smart Home: โค้ดรวมหลายเซนเซอร์แบบ non-blocking ใน loop เดียว
// ที่มา: ภาคทฤษฎี — ตัวอย่างโค้ดจากหัวข้อ: 11.3 โค้ดรวมหลายเซนเซอร์แบบ non-blocking
// ==================================================================

#include <DHT.h>
#include <LiquidCrystal_I2C.h>
#include <SoftwareSerial.h>

// ── อุปกรณ์ ──
#define DHTPIN 2
#define DHTTYPE DHT11
#define PIR_PIN 3
#define ESP_RX 4        // ต่อ TX ของ ESP
#define ESP_TX 5        // ผ่าน 1k/2k เข้า RX ของ ESP
#define RELAY_PIN 6
#define LDR_PIN A0

DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);
SoftwareSerial esp(ESP_RX, ESP_TX);

// ── ตัวแปรค่าล่าสุด ──
float temperature = 0;
float humidity = 0;
int lightLevel = 0;
int visitorCount = 0;
int lightCommand = 0;    // คำสั่งไฟจากคลาวด์

// ── นาฬิกาจังหวะของแต่ละงาน (หัวใจของ non-blocking) ──
unsigned long lastDHT = 0;       // อ่าน DHT ทุก 2 วินาที (สเปกเซนเซอร์)
unsigned long lastUpload = 0;    // ส่งขึ้นคลาวด์ทุก 20 วินาที (เว้น 15+กันชน)
unsigned long lastReadCmd = 0;   // อ่านคำสั่งทุก 5 วินาที
unsigned long lastLCD = 0;       // รีเฟรชจอทุก 1 วินาที

void setup() {
  pinMode(PIR_PIN, INPUT);
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, HIGH);   // เริ่มต้น: ปิดรีเลย์ (LOW = เปิด)

  Serial.begin(9600);
  esp.begin(9600);
  dht.begin();

  lcd.init();
  lcd.backlight();
  lcd.print("Smart Home");
  delay(1000);

  // เชื่อม WiFi ครั้งเดียวตอนเปิดเครื่อง
  sendAT("AT+CWMODE=1", 2000);
  sendAT("AT+CWJAP=\"ชื่อWiFi\",\"รหัสผ่าน\"", 8000);
}

void loop() {
  unsigned long now = millis();

  // ── งานที่ 1: เฝ้า PIR ตลอดเวลา (ทุกลูป ไม่มีเงื่อนไขเวลา) ──
  if (digitalRead(PIR_PIN) == HIGH) {
    visitorCount++;
    delay(2000);   // รอ PIR สงบ กันนับซ้ำ — delay สั้นๆ ที่ยอมรับได้
  }

  // ── งานที่ 2: อ่าน DHT ทุก 2 วินาที ──
  if (now - lastDHT >= 2000) {
    lastDHT = now;
    float t = dht.readTemperature();
    float h = dht.readHumidity();
    if (!isnan(t)) temperature = t;
    if (!isnan(h)) humidity = h;
  }

  // ── งานที่ 3: อ่าน LDR (เร็วมาก ทำทุกลูปก็ได้) ──
  lightLevel = analogRead(LDR_PIN);

  // ── งานที่ 4: ส่งขึ้นคลาวด์ทุก 20 วินาที ──
  if (now - lastUpload >= 20000) {
    lastUpload = now;
    uploadToCloud();
  }

  // ── งานที่ 5: อ่านคำสั่งไฟจากคลาวด์ทุก 5 วินาที ──
  if (now - lastReadCmd >= 5000) {
    lastReadCmd = now;
    lightCommand = readLightCommand();
  }

  // ── งานที่ 6: ทำตามคำสั่งไฟ + รีเฟรชจอทุก 1 วินาที ──
  if (lightCommand == 1) digitalWrite(RELAY_PIN, LOW);    // เปิด
  else digitalWrite(RELAY_PIN, HIGH);                     // ปิด

  if (now - lastLCD >= 1000) {
    lastLCD = now;
    updateLCD();
  }
}
