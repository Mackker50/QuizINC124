const int ldrPin = A1;  // พินที่ต่อกับ LDR
const int ledPin = 9;

const int l1 = 13; // red light 
const int l2 = 12; // green light

const int b1 = 16;
const int b2 = 17;
const int b3 = 18;
const int b4 = 19;

int score1 = 0, score2 = 0, score3 = 0, score4 = 0;


void setup() {
  pinMode(ledPin, OUTPUT);
  pinMode(l1, OUTPUT);
  pinMode(l2, OUTPUT);

  pinMode(b1, INPUT_PULLUP);
  pinMode(b2, INPUT_PULLUP);
  pinMode(b3, INPUT_PULLUP);
  pinMode(b4, INPUT_PULLUP);

  digitalWrite(l2, HIGH); 
  Serial.begin(9600); 
}

void loop() {
  int ldrValue = analogRead(ldrPin);
  int value_light = map(analogRead(A1), 0, 1023, 0, 255);


    // อ่านค่าจากปุ่ม (สมมติว่าเป็นแบบกดติดปล่อยดับ ปกติเป็น LOW)
  int b1 = digitalRead(16);
  int b2 = digitalRead(17);
  int b3 = digitalRead(18);
  int b4 = digitalRead(19);

  int closedCount = b1 + b2 + b3 + b4; // นับจำนวนสวิตช์ที่ปิด (HIGH)
  int openCount = 4 - closedCount;     // จำนวนที่เปิดคือ 4 ลบจำนวนที่ปิด

  // เงื่อนไขไฟแดง: Closed > Open
  if (closedCount > openCount) {
    digitalWrite(13, HIGH);
  } else {
    digitalWrite(13, LOW);
  }

  // เงื่อนไขไฟเขียว: Closed == Open
  if (closedCount == openCount) {
    digitalWrite(12, HIGH);
  } else {
    digitalWrite(12, LOW);
  }

  analogWrite(ledPin, value_light);

}


