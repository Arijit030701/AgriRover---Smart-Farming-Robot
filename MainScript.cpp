#define BLYNK_TEMPLATE_ID "TMPL3hLA66TuV"
#define BLYNK_TEMPLATE_NAME "agriBot"
#define BLYNK_AUTH_TOKEN "Ra0DMZfFQZEhUag1EZyqpReMk67JAmjw"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <ESP32Servo.h>

char ssid[] = "ARIJIT";
char pass[] = "Minku@113*#";

// ── Wheel Motor ──
#define ENA 14
#define IN1 27
#define IN2 26

// ── Blade Motor ──
#define ENB 12
#define IN3 13
#define IN4 15

// ── Water Pump ──
#define PUMP_EN  18
#define PUMP_IN1 32
#define PUMP_IN2 33

// ── Servo ──
#define SERVO_PIN 25

#define PWM_FREQ       1000
#define PWM_RESOLUTION 8

Servo seedServo;

// Servo timing variables
bool servoActive = false;
bool servoOpening = false;
unsigned long servoStartTime = 0;
#define SERVO_OPEN_TIME  1000
#define SERVO_CLOSE_TIME 500

void setup() {
  Serial.begin(115200);

  // Wheel
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  ledcAttach(ENA, PWM_FREQ, PWM_RESOLUTION);

  // Blade
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  ledcAttach(ENB, PWM_FREQ, PWM_RESOLUTION);

  // Pump
  pinMode(PUMP_IN1, OUTPUT);
  pinMode(PUMP_IN2, OUTPUT);
  ledcAttach(PUMP_EN, PWM_FREQ, PWM_RESOLUTION);

  // Servo
  seedServo.attach(SERVO_PIN, 500, 2400);
  seedServo.write(0);

  // Everything OFF
  wheelStop();
  bladeOFF();
  pumpOFF();

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  Serial.println("agriBot Ready!");
}

// ── Wheel ──
void wheelForward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  ledcWrite(ENA, 200);
  Serial.println("Wheel → Forward");
}
void wheelBackward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  ledcWrite(ENA, 200);
  Serial.println("Wheel → Backward");
}
void wheelStop() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  ledcWrite(ENA, 0);
  Serial.println("Wheel → Stop");
}

// ── Blade ──
void bladeON() {
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  ledcWrite(ENB, 255);
  Serial.println("Blade → ON");
}
void bladeOFF() {
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  ledcWrite(ENB, 0);
  Serial.println("Blade → OFF");
}

// ── Pump ──
void pumpON() {
  digitalWrite(PUMP_IN1, HIGH);
  digitalWrite(PUMP_IN2, LOW);
  ledcWrite(PUMP_EN, 255);
  Serial.println("Pump → ON");
}
void pumpOFF() {
  digitalWrite(PUMP_IN1, LOW);
  digitalWrite(PUMP_IN2, LOW);
  ledcWrite(PUMP_EN, 0);
  Serial.println("Pump → OFF");
}

// ── Servo trigger ──
void triggerSeed() {
  servoActive = true;
  servoOpening = true;
  servoStartTime = millis();
  seedServo.write(90);
  Serial.println("Servo → Opening");
}

// ── Handle servo timing in loop ──
void handleServo() {
  if (!servoActive) return;

  unsigned long now = millis();

  if (servoOpening && (now - servoStartTime >= SERVO_OPEN_TIME)) {
    seedServo.write(0);
    servoOpening = false;
    servoStartTime = now;
    Serial.println("Servo → Closing");
  }

  if (!servoOpening && (now - servoStartTime >= SERVO_CLOSE_TIME)) {
    servoActive = false;
    Serial.println("Seed → Dropped");
  }
}

// ── Blynk buttons ──
BLYNK_WRITE(V0) {
  if (param.asInt() == 1) wheelForward();
  else                    wheelStop();
}
BLYNK_WRITE(V1) {
  if (param.asInt() == 1) wheelBackward();
  else                    wheelStop();
}
BLYNK_WRITE(V2) {
  if (param.asInt() == 1) bladeON();
  else                    bladeOFF();
}
BLYNK_WRITE(V3) {
  if (param.asInt() == 1) pumpON();
  else                    pumpOFF();
}
BLYNK_WRITE(V4) {
  if (param.asInt() == 1) triggerSeed();
}

void loop() {
  Blynk.run();
  handleServo();
}