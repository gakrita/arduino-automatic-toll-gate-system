#include <Servo.h>

Servo myservo;

int echoPin = 12;
int trigPin = 13;

int alarmRange = 10; // Detection distance in cm

float duration, distance;

void setup() {
  myservo.attach(9);
  myservo.write(90); // Initial servo position

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  Serial.begin(9600);
}

void loop() {

  // Trigger the ultrasonic sensor
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  // Measure the echo duration
  duration = pulseIn(echoPin, HIGH);

  // Calculate the distance (cm)
  distance = duration / 58.2;

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // If an object is detected within the specified range
  if (distance > 0 && distance <= alarmRange) {

    Serial.println("Vehicle detected! Opening the gate...");

    // Move the servo from 90° to 0° (open barrier)
    for (int i = 90; i >= 0; i--) {
      myservo.write(i);
      delay(10); // Opening speed
    }

    // Keep the barrier open for a short time
    delay(500);

    // Return the servo from 0° to 90° (close barrier)
    for (int i = 0; i <= 90; i++) {
      myservo.write(i);
      delay(3); // Faster closing speed
    }
  }

  delay(100);
}