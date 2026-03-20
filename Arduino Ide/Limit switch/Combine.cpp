#include <Servo.h>

#define STEP_PIN 3
#define DIR_PIN 4
#define PRESSURE_PIN 5
#define SERVO_PIN 6

// Original limit switches
#define LIMIT_UP_PIN 18
#define LIMIT_DOWN_PIN 21

// NEW actuator limit switches
#define ACT_LIMIT_UP_PIN 10
#define ACT_LIMIT_DOWN_PIN 11

#define SPEED_DELAY 100

bool motorRunning = false;
bool direction = HIGH;
int currentPressure = 0;
int currentAngle = 0;

unsigned long lastSendTime = 0;
const unsigned long sendInterval = 100;

// For edge detection (print once)
bool prevActUpState = HIGH;
bool prevActDownState = HIGH;

Servo myServo;

void setup() {
  pinMode(STEP_PIN, OUTPUT);
  pinMode(DIR_PIN, OUTPUT);
  pinMode(PRESSURE_PIN, OUTPUT);

  // Original limit switches
  pinMode(LIMIT_UP_PIN, INPUT_PULLUP);
  pinMode(LIMIT_DOWN_PIN, INPUT_PULLUP);

  // New actuator limit switches
  pinMode(ACT_LIMIT_UP_PIN, INPUT_PULLUP);
  pinMode(ACT_LIMIT_DOWN_PIN, INPUT_PULLUP);

  analogWrite(PRESSURE_PIN, 0);

  myServo.attach(SERVO_PIN);
  myServo.write(0);

  Serial.begin(115200);
  Serial.println("4 Limit Switch System Started");
}

void loop() {

  // 1. Read Commands
  if (Serial.available()) {
    char cmd = toupper(Serial.read());

    if (cmd == 'U') {
      direction = LOW;
      motorRunning = true;
    }
    else if (cmd == 'D') {
      direction = HIGH;
      motorRunning = true;
    }
    else if (cmd == 'S') {
      motorRunning = false;
    }
    else if (cmd == 'P') {
      currentPressure = Serial.parseInt();
      analogWrite(PRESSURE_PIN, currentPressure);
    }
    else if (cmd == 'A') {
      currentAngle = Serial.parseInt();
      currentAngle = constrain(currentAngle, 0, 180);
      myServo.write(currentAngle);
    }
  }

  // 2. Read Original Limits
  bool upperLimitTriggered = (digitalRead(LIMIT_UP_PIN) == LOW);
  bool lowerLimitTriggered = (digitalRead(LIMIT_DOWN_PIN) == LOW);

  // 3. Read NEW actuator limits
  bool actUpState = digitalRead(ACT_LIMIT_UP_PIN);
  bool actDownState = digitalRead(ACT_LIMIT_DOWN_PIN);

  // 4. Print actuator limit switch press (ONLY ONCE)
  if (prevActUpState == HIGH && actUpState == LOW) {
    Serial.println("ACTUATOR UPPER LIMIT SWITCH PRESSED");
  }

  if (prevActDownState == HIGH && actDownState == LOW) {
    Serial.println("ACTUATOR LOWER LIMIT SWITCH PRESSED");
  }

  prevActUpState = actUpState;
  prevActDownState = actDownState;

  // 5. Safety Logic (original)
  if (motorRunning) {
    if ((direction == LOW && upperLimitTriggered) ||
        (direction == HIGH && lowerLimitTriggered)) {
      motorRunning = false;
    }
  }

  // 6. Send Status to ROS
  if (millis() - lastSendTime >= sendInterval) {
    Serial.print("UP:");
    Serial.print(upperLimitTriggered ? 1 : 0);
    Serial.print(" DOWN:");
    Serial.print(lowerLimitTriggered ? 1 : 0);
    Serial.print(" PRES:");
    Serial.print(currentPressure);
    Serial.print(" ANG:");
    Serial.println(currentAngle);
    lastSendTime = millis();
  }

  // 7. Move Stepper Motor
  if (motorRunning) {
    digitalWrite(DIR_PIN, direction);
    digitalWrite(STEP_PIN, HIGH);
    delayMicroseconds(SPEED_DELAY);
    digitalWrite(STEP_PIN, LOW);
    delayMicroseconds(SPEED_DELAY);
  }

  delay(20);  // debounce
}
