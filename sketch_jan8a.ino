#include <Servo.h>  // Include the Servo library

// Define Pins for Ultrasonic Sensor
int trigPin = 11;
int echoPin = 12;

// Define Pins for Servo and Street Lights (LEDs)
int servoPin = 9;
int greenLED = 6;   // Green light for open gate
int yellowLED = 7;  // Yellow light for warning
int redLED = 8;     // Red light for closed gate

// Define Pins for White LEDs (Street Lights)
int whiteLED1 = 2;
int whiteLED2 = 3;

// Create Servo object
Servo gateServo;

// Variables for ultrasonic sensor
long duration;
int distance;
int thresholdDistance = 30; // Distance threshold for car detection (in cm)
int warningTime = 5000; // Time before closing the gate (in milliseconds)

void setup() {
  // Attach the Servo to the defined pin
  gateServo.attach(servoPin);

  // Set up the pins for LEDs (Street Lights)
  pinMode(greenLED, OUTPUT);
  pinMode(yellowLED, OUTPUT);
  pinMode(redLED, OUTPUT);

  // Set up the pins for the ultrasonic sensor
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // Set up the pins for white LEDs
  pinMode(whiteLED1, OUTPUT);
  pinMode(whiteLED2, OUTPUT);

  // Start serial communication for debugging
  Serial.begin(9600);

  // Initialize the gate (closed)
  gateServo.write(0);  // 0 degree for closed position
  digitalWrite(redLED, HIGH);  // Red LED ON (closed)
  digitalWrite(greenLED, LOW); // Green LED OFF
  digitalWrite(yellowLED, LOW); // Yellow LED OFF

  // Turn on both white LEDs initially
  digitalWrite(whiteLED1, HIGH);
  digitalWrite(whiteLED2, HIGH);
}

void loop() {
  // Clear the trigPin to start fresh
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  // Send a pulse to the trigPin to trigger the ultrasonic sensor
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Read the echoPin and get the duration of the pulse
  duration = pulseIn(echoPin, HIGH);

  // Calculate the distance (speed of sound is 0.034 cm/μs)
  distance = duration * 0.034 / 2;

  // Print the distance to the Serial Monitor
  Serial.print("Distance: ");
  Serial.println(distance);

  // If the distance is less than or equal to the threshold, open the gate
  if (distance <= thresholdDistance) {
    Serial.println("Car detected, opening gate.");

    // Open the gate
    gateServo.write(90); // Move servo to 90 degrees (open gate)

    // Update street lights
    digitalWrite(greenLED, HIGH);  // Green LED ON (open)
    digitalWrite(redLED, LOW);     // Red LED OFF
    digitalWrite(yellowLED, LOW);  // Yellow LED OFF

    delay(3000);  // Keep the gate open for 3 seconds

    // Start warning before closing the gate
    digitalWrite(yellowLED, HIGH); // Yellow LED ON (warning)
    delay(warningTime);  // Wait for warning time

    // After the warning, close the gate
    gateServo.write(0);  // Move servo to 0 degrees (close gate)

    // Update street lights
    digitalWrite(greenLED, LOW);   // Green LED OFF
    digitalWrite(redLED, HIGH);    // Red LED ON (closed)
    digitalWrite(yellowLED, LOW);  // Yellow LED OFF
  } else {
    // If no car is detected, keep the gate closed
    gateServo.write(0);  // Keep the gate closed
    digitalWrite(greenLED, LOW);   // Green LED OFF
    digitalWrite(redLED, HIGH);    // Red LED ON (closed)
    digitalWrite(yellowLED, LOW);  // Yellow LED OFF
  }

  // Keep white LEDs always ON
  digitalWrite(whiteLED1, HIGH);
  digitalWrite(whiteLED2, HIGH);

  // Small delay before the next loop iteration
  delay(500);
}
