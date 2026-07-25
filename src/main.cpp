#include <Arduino.h>
#include <Servo.h>

#define PIR_PIN      2
#define BUZZER_PIN   6
#define TRIG_PIN     9
#define ECHO_PIN     10
#define SERVO_PIN    5

Servo valveServo;

long duration;
int distance;
int waterLevel;
int motion;

void setup() {

  Serial.begin(9600);

  pinMode(PIR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  valveServo.attach(SERVO_PIN);

  // Valve Open
  valveServo.write(0);

  Serial.println("===== Smart Water Tank Monitoring =====");
}

void loop() {

  // PIR Motion
  motion = digitalRead(PIR_PIN);

  // Ultrasonic Distance
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  duration = pulseIn(ECHO_PIN, HIGH);

  distance = duration * 0.034 / 2;

  // Sensor Error
  if (distance <= 0) {
    distance = 30;
  }

  // Tank Height = 30 cm
  waterLevel = map(distance, 30, 2, 0, 100);
  waterLevel = constrain(waterLevel, 0, 100);

  Serial.print("Distance : ");
  Serial.print(distance);
  Serial.print(" cm");

  Serial.print("   Water Level : ");
  Serial.print(waterLevel);
  Serial.println("%");

  // Person Detection
  if (motion == HIGH) {
    Serial.println("Person Detected");
  }

  // Tank Full
  if (waterLevel >= 80) {

    Serial.println("Status : TANK FULL");

    valveServo.write(90);      // Close Valve

    tone(BUZZER_PIN, 1000);    // Alarm

  }

  // Tank Low
  else if (waterLevel <= 20) {

    Serial.println("Status : TANK LOW");

    valveServo.write(0);       // Open Valve

    tone(BUZZER_PIN, 500);     // Alarm

  }

  // Tank Normal
  else {

    Serial.println("Status : NORMAL");

    valveServo.write(0);

    noTone(BUZZER_PIN);

  }

  Serial.println("--------------------------------");

  delay(1000);

}