// ==================================================================
// รายวิชา 30-407-241-431 ไมโครคอนโทรลเลอร์และอินเทอร์เน็ตสรรพสิ่ง (Microcontroller and Internet of Things)
// เซนเซอร์อุณหภูมิและความชื้น DHT11 (ไลบรารี DHT.h)
// ที่มา: ภาคทฤษฎี — ตัวอย่างโค้ดจากหัวข้อ: 7.4 เซนเซอร์วัดอุณหภูมิและความชื้น (DHT11)
// ==================================================================

#include <DHT.h>

const int dhtPin = 2;
DHT dht(dhtPin, DHT11);       // บอกไลบรารีว่าใช้ขา 2 กับรุ่น DHT11

void setup() {
  Serial.begin(9600);
  dht.begin();
}

void loop() {
  float h = dht.readHumidity();      // ความชื้น (%)
  float t = dht.readTemperature();   // อุณหภูมิ (องศาเซลเซียส)

  if (isnan(h) || isnan(t)) {
    Serial.println("อ่านค่าไม่สำเร็จ ลองใหม่อีกครั้ง...");
  } else {
    Serial.print("ความชื้น: ");
    Serial.print(h);
    Serial.print("%  อุณหภูมิ: ");
    Serial.print(t);
    Serial.println(" องศาเซลเซียส");
  }

  delay(2000);   // DHT11 อ่านได้ช้าสุดทุก 2 วินาที
}
