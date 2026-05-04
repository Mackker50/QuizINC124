unsigned long previousMillis = 0;  // ตัวแปรเก็บเวลาล่าสุด
const long interval = 1000;       // ตั้งช่วงเวลาที่ต้องการ (เช่น 1000 ms = 1 วินาที)

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
}

void loop() {
  // 1. อ่านเวลาปัจจุบัน
  unsigned long currentMillis = millis();

  // 2. เช็คว่า (เวลาปัจจุบัน - เวลาล่าสุด) >= ช่วงเวลาที่ตั้งไว้หรือยัง?
  if (currentMillis - previousMillis >= interval) {
    // 3. อัปเดตเวลาล่าสุด
    previousMillis = currentMillis;

    // 4. สั่งให้ทำงานที่ต้องการ (เช่น สลับสถานะไฟ LED)
    digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
  }

  // บรรทัดนี้สามารถเขียน Code อื่นๆ ให้ทำงานขนานกันไปได้เลย โดยไม่โดนขัดจังหวะ
}