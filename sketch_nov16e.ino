#include <Servo.h>

// --- Servo ---
Servo myservo;
int angle = 0;
int step = 1;

// --- Potentiometer ---
const int potPin = A1;
int speedDelay = 20;

// --- Ultrasonic ---
const int trigPin = 11;
const int echoPin = 12;
long duration;
int distance = 0;

unsigned long previousMillis = 0;

// -----------------------
// خواندن فاصله
// -----------------------
int readUltrasonic() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH, 20000);

  // هیچ جسمی نیست
  if (duration == 0) return -1;

  int d = duration * 0.034 / 2;

  // مقدارهای اشتباه صفر را حذف می‌کنیم
  if (d == 0) return -1;

  // محدودیت به ۳۰ سانتی‌متر
  if (d > 30) d = 30;

  return d;
}

// -----------------------
void setup() {
  myservo.attach(3);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  Serial.begin(9600);
}

// -----------------------
void loop() {

  int potValue = analogRead(potPin);
  speedDelay = map(potValue, 0, 1023, 5, 40);

  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= speedDelay) {
    previousMillis = currentMillis;

    angle += step;

    if (angle >= 180) { angle = 180; step = -step; }
    if (angle <= 0)   { angle = 0;   step = -step; }

    myservo.write(angle);

    distance = readUltrasonic();

    Serial.print(angle);
    Serial.print(",");
    Serial.println(distance);
  }
}
