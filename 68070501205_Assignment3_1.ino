// กำหนดพิน
const int segmentPins[] = {6, 7, 8, 9, 10, 11, 12, 13}; // a-g และ dp
const int digitPins[] = {4, 3, 2}; 
const int statusLed = 5; 
const int buttonPins[] = {16, 17, 18, 19};
const int potPin = A1;

bool display_data[10][8] = { 
  {1,1,1,1,1,1,0,0}, {0,1,1,0,0,0,0,0}, {1,1,0,1,1,0,1,0},
  {1,1,1,1,0,0,1,0}, {0,1,1,0,0,1,1,0}, {1,0,1,1,0,1,1,0},
  {1,0,1,1,1,1,1,0}, {1,1,1,0,0,0,0,0}, {1,1,1,1,1,1,1,0},
  {1,1,1,1,0,1,1,0}
};

int currentState = 1;      
int lastState = -1;        
int countdownVal = 0;
unsigned long prevMillisLED = 0;
unsigned long prevMillisCount = 0;
bool statusLedState = LOW;
int select = 0;
unsigned long lastMultiplex = 0;

void setup() {
  for (int i = 6; i <= 13; i++) pinMode(i, OUTPUT);
  for (int i = 0; i < 3; i++) pinMode(digitPins[i], OUTPUT);
  for (int i = 0; i < 4; i++) pinMode(buttonPins[i], INPUT_PULLUP);
  pinMode(statusLed, OUTPUT);
  Serial.begin(9600);
}

void PrintSerial() {
  Serial.print("State: ");
  Serial.println(currentState);
}

void loop() {
  handleButtons();

  if (currentState != lastState) {
    PrintSerial();
    lastState = currentState;
  }

  if (currentState == 1) {
    // --- วิธีแก้: สั่งปิดเฉพาะ Digit เพื่อให้จอมืด แต่ไม่ต้องสั่ง LOW ที่ขา Segment ซ้ำๆ ---
    for (int i = 0; i < 3; i++) digitalWrite(digitPins[i], HIGH); 
    blinkAction(500); // กระพริบทุก 0.5 วินาที
  } 
  else if (currentState == 2) {
    digitalWrite(statusLed, HIGH); 
    int val = map(analogRead(potPin), 0, 1023, 0, 120);
    displayNumber(val);
  } 
  else if (currentState == 3) {
    blinkAction(100); // กระพริบเร็วๆ ตอนนับถอยหลัง
    if (countdownVal >= 0) {
      displayNumber(countdownVal);
      if (millis() - prevMillisCount >= 100) { 
        prevMillisCount = millis();
        countdownVal--;
      }
    } else {
      currentState = 1;
    }
  }
}

void handleButtons() {
  if (digitalRead(buttonPins[0]) == LOW) currentState = 1;
  if (digitalRead(buttonPins[1]) == LOW) currentState = 2;
  if (digitalRead(buttonPins[2]) == LOW && currentState != 3) {
    currentState = 3;
    countdownVal = map(analogRead(potPin), 0, 1023, 0, 120);
  }
}

// ฟังก์ชันกระพริบที่ใช้ร่วมกัน
void blinkAction(int interval) {
  if (millis() - prevMillisLED >= interval) {
    prevMillisLED = millis();
    statusLedState = !statusLedState;
    
    // กระพริบไฟ LED ขา 5
    digitalWrite(statusLed, statusLedState);
    
    // ถ้าอยู่ใน State 1 ให้กระพริบขา Segment (6-12) ไปด้วยตามโจทย์
    if (currentState == 1) {
      for (int i = 6; i <= 13; i++) {
        digitalWrite(i, statusLedState);
      }
    }
  }
}

void displayNumber(int num) {
  int d[3] = {num / 100, (num / 10) % 10, num % 10};
  if (millis() - lastMultiplex >= 2) {
    lastMultiplex = millis();
    
    // Blanking: ปิดทุกหลักก่อนเปลี่ยน
    for(int i=0; i<3; i++) digitalWrite(digitPins[i], HIGH); 

    select = (select + 1) % 3;

    // ส่งข้อมูล Segment a-g
    for (int i = 0; i < 7; i++) {
      digitalWrite(6 + i, display_data[d[select]][i]);
    }
    
    // จุดทศนิยมขา 13
    digitalWrite(13, (num >= 100) ? HIGH : LOW);

    // เปิดหลักที่เลือก
    digitalWrite(digitPins[select], LOW); 
  }
}