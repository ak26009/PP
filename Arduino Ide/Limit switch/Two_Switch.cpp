#define LIMIT_UP_PIN 10
#define LIMIT_DOWN_PIN 11

bool prevUpState = HIGH;
bool prevDownState = HIGH;

void setup() {
  Serial.begin(115200);

  pinMode(LIMIT_UP_PIN, INPUT_PULLUP);
  pinMode(LIMIT_DOWN_PIN, INPUT_PULLUP);

  Serial.println("Actuator Limit Switch Test Started");
}

void loop() {
  bool currentUpState = digitalRead(LIMIT_UP_PIN);
  bool currentDownState = digitalRead(LIMIT_DOWN_PIN);

  // Detect press (HIGH → LOW transition)
  if (prevUpState == HIGH && currentUpState == LOW) {
    Serial.println("UPPER LIMIT SWITCH PRESSED");
  }

  if (prevDownState == HIGH && currentDownState == LOW) {
    Serial.println("LOWER LIMIT SWITCH PRESSED");
  }

  // Update previous state
  prevUpState = currentUpState;
  prevDownState = currentDownState;

  delay(20);  // debounce
}
