// กำหนดขา Segment A-G และจุด (DP)
const int segmentPins[] = {2, 3, 4, 5, 6, 7, 8}; // A, B, C, D, E, F, G
// กำหนดขาเลือกหลัก (Digit 1, 2, 3)
const int digitPins[] = {9, 10, 11};

// รูปแบบตัวเลข 0-9 สำหรับ Common Cathode (1 = ติด, 0 = ดับ)
const byte numbers[10] = {
  0b00111111, // 0
  0b00000110, // 1
  0b01011011, // 2
  0b01001111, // 3
  0b01100110, // 4
  0b01101101, // 5
  0b01111101, // 6
  0b00000111, // 7
  0b01111111, // 8
  0b01101111  // 9
};

int lightIntensity = 0;

void setup() {
  for (int i = 0; i < 7; i++) pinMode(segmentPins[i], OUTPUT);
  for (int i = 0; i < 3; i++) pinMode(digitPins[i], OUTPUT);
  Serial.begin(9600);
}

void loop() {
  // อ่านค่าแสงและแปลงช่วง 0-1023 เป็น 0-999 เพื่อโชว์บน 3 หลัก
  int rawValue = analogRead(A0);
  lightIntensity = map(rawValue, 0, 1023, 0, 999);

  // แสดงผลแบบ Multiplexing (วนแสดงทีละหลักอย่างรวดเร็ว)
  displayNumber(lightIntensity);
}

void displayNumber(int num) {
  int digits[3];
  digits[0] = num / 100;          // หลักร้อย
  digits[1] = (num / 10) % 10;    // หลักสิบ
  digits[2] = num % 10;           // หลักหน่วย

  for (int i = 0; i < 3; i++) {
    clearSegments();
    
    // ส่งข้อมูลตัวเลขเข้า Segment
    showDigit(digits[i]);
    
    // เปิดขา Digit ที่ต้องการแสดง
    digitalWrite(digitPins[i], LOW); // สำหรับ Common Cathode (LOW = ON)
    delay(5);                        // หน่วงเวลาสั้นๆ ให้ตามนุษย์มองไม่ทัน
    digitalWrite(digitPins[i], HIGH); // ปิดหลักนี้ก่อนไปหลักถัดไป
  }
}

void showDigit(int n) {
  for (int i = 0; i < 7; i++) {
    digitalWrite(segmentPins[i], bitRead(numbers[n], i));
  }
}

void clearSegments() {
  for (int i = 0; i < 7; i++) digitalWrite(segmentPins[i], LOW);
}