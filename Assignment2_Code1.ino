/////////////////////// SetUp Pin Mapping ///////////////////////////////////
const int ledPin[] = {6, 7, 8, 9, 10, 11, 12, 13}; // LED D6-D13
const int buttonA = 17; // Sensor A (S2) - Door
const int buttonB = 18; // Sensor B (S3) - Window
const int buttonC = 19; // Sensor C (S4) - Motion
const int buttonD = 16; // System ON/OFF (S1) - Toggle Switch

////////////////////////////// State & Variables /////////////////////////////
int state = 1;         // 1=OFF, 2=ON (Armed), 3=Alarm
unsigned long ledTime = 0;
int ledCnt = 0;
int ledState = LOW;

// ตัวแปรสำหรับ Debounce (ป้องกันปุ่มเด้ง)
int lastButtonStateD = HIGH;
unsigned long lastDebounceTimeD = 0;
const unsigned long debounceDelay = 50; 

void setup() {
  for(int i=0; i<8; i++) {
    pinMode(ledPin[i], OUTPUT);
    digitalWrite(ledPin[i], LOW);
  }
  pinMode(buttonA, INPUT_PULLUP);
  pinMode(buttonB, INPUT_PULLUP);
  pinMode(buttonC, INPUT_PULLUP);
  pinMode(buttonD, INPUT_PULLUP);
  
  Serial.begin(9600);
  PrintSerialState();
}

void loop() {
  unsigned long currentMillis = millis();

  int readingD = digitalRead(buttonD);

  if (readingD != lastButtonStateD) {
    lastDebounceTimeD = currentMillis; 
  }

  if ((currentMillis - lastDebounceTimeD) > debounceDelay) {
    if (readingD == LOW && ledState == LOW) { 
      if (state == 1) {
        state = 2; 
      } else {
        state = 1; 
      }
      clearLeds();
      PrintSerialState();
      ledState = HIGH; 
    }
  }

  if (readingD == HIGH) {
    ledState = LOW; 
  }
  lastButtonStateD = readingD;
  if (state == 1) { 
    if (currentMillis - ledTime >= 50) {
      ledTime = currentMillis;
      digitalWrite(ledPin[ledCnt], LOW);
      ledCnt = (ledCnt + 1) % 8;
      digitalWrite(ledPin[ledCnt], HIGH);
    }
  } 
  
  else if (state == 2) { 
    digitalWrite(ledPin[0], HIGH); 
    if (digitalRead(buttonA) == LOW || digitalRead(buttonB) == LOW || digitalRead(buttonC) == LOW) {
      state = 3; 
      clearLeds();
      PrintSerialState();
      ledTime = currentMillis;
    }
  } 
  
  else if (state == 3) { 
    if (currentMillis - ledTime >= 110) {
      ledTime = currentMillis;
      static bool flash = LOW;
      flash = !flash;
      for(int i=0; i<8; i++) digitalWrite(ledPin[i], flash);
    }
  }
}

void clearLeds() {
  for(int i=0; i<8; i++) digitalWrite(ledPin[i], LOW);
  ledCnt = 0;
}

void PrintSerialState() {
  Serial.print("Current State: ");
  if (state == 1) Serial.println("1 (OFF)");
  else if (state == 2) Serial.println("2 (ON)");
  else if (state == 3) Serial.println("3 (ALARM!)");
}