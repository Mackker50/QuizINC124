const int buttonPin1 = 16;
const int buttonPin2 = 17;
const int buttonPin3 = 18;
const int ledPin = 13;

int buttonState[3] = {HIGH, HIGH, HIGH};
int lastButtonState[3] = {HIGH, HIGH, HIGH};

int currentState = 1; 

long lastDebounceTime = 0;
long debounceDelay = 50;

void setup() {
  pinMode(buttonPin1, INPUT_PULLUP);
  pinMode(buttonPin2, INPUT_PULLUP);
  pinMode(buttonPin3, INPUT_PULLUP);
  Serial.begin(9600);
}

void loop() {
  // Check each button
  if (checkButton(buttonPin1, 0)) {
    handleInput(1);
  } 
  if (checkButton(buttonPin2, 1)) {
    handleInput(2);
  } 
  if (checkButton(buttonPin3, 2)) {
    handleInput(3);
  }
} 

void handleInput(int buttonPressed) {
  int nextState = currentState;
  //////////// STEAGE CONFIX //////////////////////////////////
  if (currentState == 1) {
    if (buttonPressed == 2) nextState = 2;
  } 
  else if (currentState == 2) {
    if (buttonPressed == 3) nextState = 3;
  } 
  else if (currentState == 3) {
    if(millis() - ledtimes >= 500){
      ledState = !ledState
      for (int i = 0; i < 7 ; i++){
        digitalWrite(led)
      }
    }
    if (buttonPressed == 1) nextState = 1;
  }

///////////////////////////////////////////////////////////////////
  if (nextState != currentState) {
    currentState = nextState;
    PrintSerial();
  }
}

boolean checkButton(int pin, int index) {
  int reading = digitalRead(pin);
  boolean pressed = false;

  if (reading != lastButtonState[index]) {
    delay(debounceDelay); 
    reading = digitalRead(pin);
    if (reading == LOW && lastButtonState[index] == HIGH) {
      pressed = true;
    }
  }
  lastButtonState[index] = reading;
  return pressed;
}

void PrintSerial() {
  Serial.print("State: ");
  Serial.println(currentState);
}