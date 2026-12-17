// ==================================================================
// รายวิชา 30-407-241-432 การฝึกปฏิบัติการไมโครคอนโทรลเลอร์และอินเทอร์เน็ตสรรพสิ่ง (Practice of Microcontroller and Internet of Things)
// เฉลยขั้นที่ 2: ตัวกรองค่าเฉลี่ยเคลื่อนที่ N=8 ด้วยอาเรย์วงกลม
// ที่มา: ภาคปฏิบัติ — **ขั้นที่ 2 — โค้ดเต็ม:**
// ==================================================================

const int N = 8;
int readings[N];
int idx = 0;
long sum = 0;

void setup() {
  Serial.begin(9600);
  int first = analogRead(A0);
  for (int i = 0; i < N; i++) readings[i] = first;
  sum = (long)first * N;            // ให้ sum สอดคล้องกับข้อมูลตั้งต้น
}

void loop() {
  int v = analogRead(A0);
  sum -= readings[idx];
  readings[idx] = v;
  sum += v;
  idx = (idx + 1) % N;

  Serial.print(v);
  Serial.print(" ");
  Serial.println((float)sum / N);
  delay(50);
}
