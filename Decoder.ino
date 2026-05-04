const int pinA = 16;
const int pinB = 17;
const int pinC = 18;

bool X[8];

void setup() {
  pinMode(pinA, INPUT_PULLUP);
  pinMode(pinB, INPUT_PULLUP);
  pinMode(pinC, INPUT_PULLUP);

  for (int i = 6; i <= 13; i++) {
    pinMode(i, OUTPUT);
  }
}

void loop() {

  bool A = !digitalRead(pinA);
  bool B = !digitalRead(pinB);
  bool C = !digitalRead(pinC);

  // 3-to-8 Decoder Logic
  X[0] = !A && !B && !C;
  X[1] = !A && !B &&  C;
  X[2] = !A &&  B && !C; 
  X[3] = !A &&  B &&  C;
  X[4] =  A && !B && !C;
  X[5] =  A && !B &&  C;
  X[6] =  A &&  B && !C;
  X[7] =  A &&  B &&  C;

  // Output the results to pins 6-13
  for (int j = 0; j <= 7; j++) {
    digitalWrite(j + 6, X[j]);
  }
}

