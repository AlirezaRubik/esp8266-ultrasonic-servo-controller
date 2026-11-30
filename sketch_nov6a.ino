#include <Servo.h>

// NodeMCU ESP8266 Pin Definitions
const int TRIG_PIN  = D1;  // GPIO 5
const int ECHO_PIN  = D2;  // GPIO 4
const int SERVO_PIN = D5;  // GPIO 14

Servo myServo;

// Sensor polling schedule (milliseconds)
unsigned long lastSensorReadTime = 0;
const unsigned long SENSOR_INTERVAL = 40; // Fast polling interval (every 40 ms)

// State Machine Definition
enum DoorState {
  IDLE,          // Servo at 0 degrees, waiting for target detection
  STEP_ONE_LEFT, // Servo at 90 degrees, holding for 7 seconds
  STEP_TWO_LEFT  // Servo at 180 degrees, holding before resetting
};

DoorState currentState = IDLE;
unsigned long stepStartTime = 0;
const unsigned long WAIT_TIME_MS      = 7000; // 7 seconds delay at 90 degrees
const unsigned long HOLD_OPEN_TIME_MS = 2000; // 2 seconds hold at 180 degrees before reset

/**
 * @brief Calculates accurate distance in centimeters using the ultrasonic sensor.
 * @return float Distance in cm, or 999.0 if out of range/timeout.
 */
float getDistanceCM() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  
  // Timeout set to 25ms (approx. 4 meters max range)
  long duration = pulseIn(ECHO_PIN, HIGH, 25000);
  
  if (duration == 0) {
    return 999.0; // Echo timeout or out of range
  }
  return (duration * 0.0343) / 2.0;
}

void setup() {
  Serial.begin(115200);
  delay(200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  myServo.attach(SERVO_PIN);
  myServo.write(0); // Initialize servo position at 0 degrees
}

void loop() {
  unsigned long currentMillis = millis();

  // 1. Non-blocking ultrasonic sensor periodic reading
  if (currentMillis - lastSensorReadTime >= SENSOR_INTERVAL) {
    lastSensorReadTime = currentMillis;
    
    float distance = getDistanceCM();
    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");

    // Trigger condition: If idle and obstacle detected within 7 cm
    if (currentState == IDLE && distance > 0.0 && distance < 7.0) {
      Serial.println("-> Target detected! Moving servo to 90 degrees.");
      myServo.write(90);             
      stepStartTime = currentMillis; 
      currentState = STEP_ONE_LEFT;
    }
  }

  // 2. Non-blocking State Machine for Servo Sequence
  switch (currentState) {
    case IDLE:
      // Waiting for distance < 7 cm trigger
      break;

    case STEP_ONE_LEFT:
      // After 7 seconds elapsed, move to 180 degrees
      if (currentMillis - stepStartTime >= WAIT_TIME_MS) {
        Serial.println("-> 7s elapsed. Moving servo to 180 degrees.");
        myServo.write(180);            
        stepStartTime = currentMillis; 
        currentState = STEP_TWO_LEFT;
      }
      break;

    case STEP_TWO_LEFT:
      // After holding 2 seconds at 180 degrees, reset back to 0 degrees
      if (currentMillis - stepStartTime >= HOLD_OPEN_TIME_MS) {
        Serial.println("-> Resetting servo to 0 degrees. Ready for next cycle.");
        myServo.write(0);
        currentState = IDLE; // Return to IDLE state for continuous loop
      }
      break;
  }
}
