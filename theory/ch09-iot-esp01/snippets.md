# ตัวอย่างโค้ดย่อยจากบทที่ 9

> ชิ้นส่วนโค้ดประกอบการอ่านจากหนังสือ (ไม่ใช่โปรแกรมเต็มที่อัปโหลดได้) — โปรแกรมที่คอมไพล์และอัปโหลดได้อยู่ในโฟลเดอร์ sketch ข้างกัน

## **ขั้นที่ 1 — สำรวจเครือข่ายรอบตัว:** พิมพ์ `AT+CWLAP` แล้ว ESP จะรายชื่อ WiFi ทุกตัวที่จับสัญญาณได้ ทีละบรรทัด:

```text
+CWLAP:(3,"HomeWiFi_2.4G",-55,"a2:xx:xx:...",6)
```

## **ขั้นที่ 3 — เข้าเครือข่าย:** พิมพ์ชื่อกับรหัสของคุณลงไป (คร่อมด้วยเครื่องหมายคำพูดครบทั้งคู่):

```text
AT+CWJAP="HomeWiFi_2.4G","12345678"
```

## **ขั้นที่ 3 — เข้าเครือข่าย:** พิมพ์ชื่อกับรหัสของคุณลงไป (คร่อมด้วยเครื่องหมายคำพูดครบทั้งคู่):

```text
WIFI CONNECTED
WIFI GOT IP
OK
```

## **ขั้นที่ 5 — ทดสอบออกโลกจริง:** `AT+PING="google.com"` → ได้ `+PING:` ตามด้วยเวลาตอบกลับ (มิลลิวินาที)

```text
AT+CIPSTART="TCP","example.com",80
AT+CIPSEND=37
GET / HTTP/1.1
Host: example.com

```

## **ขั้นที่ 5 — ทดสอบออกโลกจริง:** `AT+PING="google.com"` → ได้ `+PING:` ตามด้วยเวลาตอบกลับ (มิลลิวินาที)

```text
AT+CIPMUX=1
AT+CIPSERVER=1,80
AT+CIFSR
```

## **ขั้นที่ 5 — ทดสอบออกโลกจริง:** `AT+PING="google.com"` → ได้ `+PING:` ตามด้วยเวลาตอบกลับ (มิลลิวินาที)

```text
AT+CIPSEND=0,20
Hello from ESP-01!
```

## **ขั้นที่ 5 — ทดสอบออกโลกจริง:** `AT+PING="google.com"` → ได้ `+PING:` ตามด้วยเวลาตอบกลับ (มิลลิวินาที)

```text
api.thingspeak.com/update?api_key=XXXXXXXXXXXX&field1=50
```

## 9.6 Lab Exercise: เชื่อม WiFi สำเร็จครั้งแรก + ข้อมูลชุดแรกบนคลาวด์

```text
   AT+CIPSTART="TCP","api.thingspeak.com",80
   AT+CIPSEND=44
   GET /update?api_key=XXXXXXXXXXXX&field1=50
```

