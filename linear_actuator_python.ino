// Arduino listens for serial commands from Python
// Commands: 'E' = Extend, 'R' = Retract, 'S' = Stop

const int ENA_PIN = 7;
const int IN1_PIN = 6;
const int IN2_PIN = 4;

void setup() {
  Serial.begin(9600);
  pinMode(ENA_PIN, OUTPUT);
  pinMode(IN1_PIN, OUTPUT);
  pinMode(IN2_PIN, OUTPUT);
  analogWrite(ENA_PIN, 255);
  // Start stopped
  digitalWrite(IN1_PIN, LOW);
  digitalWrite(IN2_PIN, LOW);
  Serial.println("READY");
}

void loop() {
  if (Serial.available() > 0) {
    char cmd = Serial.read();
    switch (cmd) {
      case 'E':  // Extend
        digitalWrite(IN1_PIN, LOW);
        digitalWrite(IN2_PIN, HIGH);
        Serial.println("EXTENDING");
        break;
      case 'R':  // Retract
        digitalWrite(IN1_PIN, HIGH);
        digitalWrite(IN2_PIN, LOW);
        Serial.println("RETRACTING");
        break;
      case 'S':  // Stop
        digitalWrite(IN1_PIN, LOW);
        digitalWrite(IN2_PIN, LOW);
        Serial.println("STOPPED");
        break;
    }
  }
}