// Pin Definitions
const int tempPin = A0;
const int lightPin = A1;
const int buzzerPin = 8;
const int ledPin = 9;

// System Thresholds
const float TEMP_THRESHOLD = 25.0; // Alert if above 25 degrees Celsius
const int LIGHT_THRESHOLD = 400;   // Turn on lights if reading falls below 400

void setup() {
  // Initialize serial communication for debugging and monitoring
  Serial.begin(9600);

  // Configure actuator pins as outputs
  pinMode(buzzerPin, OUTPUT);
  pinMode(ledPin, OUTPUT);
  
  // Note: Analog pins (A0, A1) are inputs by default, no setup required.
}

void loop() {
  // 1. Read raw analog values from sensors (0 - 1023)
  int tempReading = analogRead(tempPin);
  int lightReading = analogRead(lightPin);

  // 2. Convert raw temperature reading to Celsius
  // The Arduino maps 0-5V to 0-1023. The TMP36 has a 500mV offset.
  float voltage = tempReading * (5.0 / 1024.0);
  float tempC = (voltage - 0.5) * 100.0;

  // Print to Serial Monitor for debugging
  Serial.print("Temp: ");
  Serial.print(tempC);
  Serial.print(" C | Light: ");
  Serial.println(lightReading);

  // 3. Evaluate Temperature Logic
  if (tempC > TEMP_THRESHOLD) {
    tone(buzzerPin, 1000); // Trigger alert: sound buzzer at 1000Hz
  } else {
    noTone(buzzerPin);     // Safe state: silence buzzer
  }

  // 4. Evaluate Ambient Light Logic
  if (lightReading < LIGHT_THRESHOLD) {
    digitalWrite(ledPin, HIGH); // Turn on facility lighting
  } else {
    digitalWrite(ledPin, LOW);  // Turn off facility lighting
  }

  // Small delay to stabilize readings
  delay(500); 
}