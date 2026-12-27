// SMART MULTI-GAS LEAKAGE DETECTION SYSTEM
// MQ-2 + MQ-4 + Arduino Uno

const int MQ2_PIN = A5;
const int MQ4_PIN = A4;

const int GREEN_LED = 8;
const int RED_LED = 9;
const int BUZZER = 7;

// Initial threshold values.
// Calibrate these using your actual sensor readings.
int MQ2_THRESHOLD = 400;
int MQ4_THRESHOLD = 400;

// Sensor stabilization period
const unsigned long WARMUP_TIME = 60000;
unsigned long startTime;

void setup() {
  Serial.begin(9600);

  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);
  digitalWrite(BUZZER, LOW);

  startTime = millis();

  Serial.println("SMART MULTI-GAS DETECTION SYSTEM");
  Serial.println("Sensors are warming up...");
}

void loop() {

  int mq2Value = analogRead(MQ2_PIN);
  int mq4Value = analogRead(MQ4_PIN);

  Serial.print("MQ-2 Reading: ");
  Serial.print(mq2Value);

  Serial.print(" | MQ-4 Reading: ");
  Serial.println(mq4Value);

  // Wait for initial stabilization
  if (millis() - startTime < WARMUP_TIME) {
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(RED_LED, LOW);
    digitalWrite(BUZZER, LOW);

    Serial.println("Warming up...");
    delay(1000);
    return;
  }

  bool mq2Alert = mq2Value > MQ2_THRESHOLD;
  bool mq4Alert = mq4Value > MQ4_THRESHOLD;

  if (mq2Alert || mq4Alert) {

    // Gas detected
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(RED_LED, HIGH);
    digitalWrite(BUZZER, HIGH);

    if (mq2Alert && mq4Alert) {
      Serial.println("WARNING: BOTH SENSORS TRIGGERED!");
    }
    else if (mq2Alert) {
      Serial.println("WARNING: MQ-2 THRESHOLD EXCEEDED!");
    }
    else {
      Serial.println("WARNING: MQ-4 THRESHOLD EXCEEDED!");
    }

  }
  else {

    // Normal condition
    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(RED_LED, LOW);
    digitalWrite(BUZZER, LOW);

    Serial.println("STATUS: NORMAL AIR CONDITION");
  }

  delay(500);
}