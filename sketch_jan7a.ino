#include <Servo.h>

Servo s1, s2, s3, s4, s5;

const int trigPin = 8;
const int echoPin = 9;

long duration;
int distance;

void setup() {
  s1.attach(2);
  s2.attach(3);
  s3.attach(4);
  s4.attach(5);
  s5.attach(6);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  openHand();   // force open at start
}

void loop() {
  distance = getDistance();

  if (distance > 0 && distance <= 15) {
    closeHand();
  } else {
    openHand();
  }

  delay(150);
}

// ---------- FUNCTIONS ----------

int getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH, 25000); // timeout added

  if (duration == 0) return -1; // no echo

  return duration * 0.034 / 2;
}

void closeHand() {
  s1.write(170);//middle finder
  s2.write(10);//thumb
  s3.write(170);//middle finger
  s4.write(170);//index finger
  s5.write(170);//little finger
}

void openHand() {
  s1.write(10);
  s2.write(170);
  s3.write(10);
  s4.write(10);
  s5.write(10);
}