
#include <Servo.h>

#define TRIG_PIN 9
#define ECHO_PIN 10
#define SERVO_PIN 6

Servo gateServo;

long duration;
int distance;

void setup() {
  Serial.begin(9600);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  gateServo.attach(SERVO_PIN);

  // Gate initially closed
  gateServo.write(0);

  Serial.println("AUTO GATE PRO READY");
}

void loop() {

  // Ultrasonic distance measurement
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  duration = pulseIn(ECHO_PIN, HIGH, 30000);

  distance = duration * 0.034 / 2;

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // Vehicle detected within 15 cm
  if (distance > 0 && distance <= 15) {

    Serial.println("Vehicle Detected!");
    Serial.println("Gate Opening...");

    gateServo.write(90);
    delay(3000);

    Serial.println("Gate Closing...");

    gateServo.write(0);
    delay(1000);
  }

  delay(100);
}
