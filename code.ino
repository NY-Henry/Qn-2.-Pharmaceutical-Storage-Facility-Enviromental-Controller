/*
 * Project: Pharmaceutical Facility Environmental Monitor
 * Description: Embedded system to monitor ambient temperature and light levels.
 * Triggers an audible alarm if temperature exceeds safe thresholds, and 
 * automatically activates facility lighting in low-light conditions.
 */

// --- Hardware Pin Definitions ---
const int TEMPERATURE_SENSOR_PIN = A0; // Connected to TMP36 Vout
const int PHOTORESISTOR_PIN = A1;      // Connected to LDR voltage divider
const int ALERT_BUZZER_PIN = 8;        // Piezo buzzer for thermal alert
const int FACILITY_LIGHT_PIN = 9;      // LED for ambient lighting

// --- System Operational Thresholds ---
const float MAX_SAFE_TEMPERATURE_C = 25.0; // Maximum acceptable temperature in Celsius
const int MIN_AMBIENT_LIGHT_LEVEL = 400;   // ADC threshold indicating low ambient light

void setup() {
  // Initialize serial interface for real-time telemetry and debugging
  Serial.begin(9600);

  // Configure actuator pins as digital outputs
  pinMode(ALERT_BUZZER_PIN, OUTPUT);
  pinMode(FACILITY_LIGHT_PIN, OUTPUT);
  
  // Note: Analog pins (A0, A1) are configured as inputs by the microcontroller implicitly.
}

void loop() {
  // 1. Acquire raw sensor data
  // The Arduino's 10-bit ADC converts 0-5V analog signals into discrete integers (0-1023).
  int rawTemperatureAdcValue = analogRead(TEMPERATURE_SENSOR_PIN);
  int rawLightAdcValue = analogRead(PHOTORESISTOR_PIN);

  // 2. Process Temperature Data
  // Map the 10-bit ADC value back to a physical voltage (5V reference)
  float sensorVoltage = rawTemperatureAdcValue * (5.0 / 1024.0);
  // TMP36 characteristic equation: 500mV offset, 10mV per degree Celsius
  float currentTemperatureC = (sensorVoltage - 0.5) * 100.0;

  // Output telemetry to Serial Monitor for system validation
  Serial.print("Current Temp: ");
  Serial.print(currentTemperatureC);
  Serial.print(" C | Ambient Light ADC: ");
  Serial.println(rawLightAdcValue);

  // 3. Evaluate Temperature Safety Logic
  if (currentTemperatureC > MAX_SAFE_TEMPERATURE_C) {
    // Threshold exceeded: Generate a 1000Hz PWM signal to sound the alarm
    tone(ALERT_BUZZER_PIN, 1000); 
  } else {
    // Safe condition: Halt PWM signal to silence the alarm
    noTone(ALERT_BUZZER_PIN);     
  }

  // 4. Evaluate Ambient Lighting Logic
  if (rawLightAdcValue < MIN_AMBIENT_LIGHT_LEVEL) {
    // Low light detected: Drive pin HIGH (5V) to activate facility lights
    digitalWrite(FACILITY_LIGHT_PIN, HIGH); 
  } else {
    // Sufficient light: Drive pin LOW (0V) to deactivate lights
    digitalWrite(FACILITY_LIGHT_PIN, LOW);  
  }

  // Allow ADC and serial buffer to stabilize before the next sampling cycle
  delay(500); 
}