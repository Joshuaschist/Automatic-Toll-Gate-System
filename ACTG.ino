#include <Servo.h>

#define TRIGGER_PIN  9   // Arduino pin connected to ultrasonic trigger
#define ECHO_PIN     8   // Arduino pin connected to ultrasonic echo
#define SERVO_PIN    10  // Arduino pin connected to servo signal
#define LED_PIN      7   // Arduino pin connected to LED
#define MAX_DISTANCE 20  // Distance threshold in cm

Servo servo;

void setup() {
  Serial.begin(9600);
  pinMode(TRIGGER_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  servo.attach(SERVO_PIN);
  pinMode(LED_PIN, OUTPUT);

  digitalWrite(LED_PIN, LOW); // ensure LED starts OFF
}

void loop() {
  long duration, distance;

  // Send ultrasonic pulse
  digitalWrite(TRIGGER_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIGGER_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIGGER_PIN, LOW);

  duration = pulseIn(ECHO_PIN, HIGH);
  distance = (duration / 2) / 29.1; // Convert to cm

  if (distance <= MAX_DISTANCE && distance > 0) {
    // Object detected
    digitalWrite(LED_PIN, HIGH);  // Turn ON LED
    servo.write(90);              // Open lid
    delay(1000);
  } 
  else {
    // No object
    digitalWrite(LED_PIN, LOW);   // Turn OFF LED
    servo.write(0);               // Close lid
  }

  // Serial monitoring
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  delay(500); // Half-second delay for smoother action
}
