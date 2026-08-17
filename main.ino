// ---------------------------------------------------------
// Project: Smart Plant Watering System
// Description: Automated irrigation with power-optimized pulsing
// ---------------------------------------------------------

// Define pins
const int soilSensorPin = A0;  // Analog pin connected to soil moisture sensor
const int relayPin = 7;        // Digital pin connected to the relay module (IN)

// Threshold for dryness (Adjust based on your sensor calibration)
const int thresholdValue = 650; 

void setup() {
  Serial.begin(9600);           // Initialize serial communication for debugging
  pinMode(relayPin, OUTPUT);    // Set relay pin as an output
  digitalWrite(relayPin, HIGH); // Ensure pump is OFF initially (Active-LOW relay)
}

void loop() {
  int sensorValue = analogRead(soilSensorPin); // Read moisture level from sensor
  
  // Print readings to Serial Monitor
  Serial.print("Soil Moisture Value: ");
  Serial.println(sensorValue);

  // If dry, pulse the pump safely to prevent battery brownouts
  if (sensorValue > thresholdValue) {
    Serial.println("Status: Soil is DRY. Pulsing pump for 2 seconds.");
    
    unsigned long startTime = millis(); // Track runtime for safety timeout
    
    // Run for 2000ms (2s), rest for 1000ms (1s) repeatedly until wet
    while (analogRead(soilSensorPin) > thresholdValue) {
      digitalWrite(relayPin, LOW);   // Turn ON relay (Pump ON)
      delay(2000);                   // Run for 2 seconds
      digitalWrite(relayPin, HIGH);  // Turn OFF relay (Pump OFF)
      delay(1000);                   // Rest for 1 second to let battery recover
      
      // Safety cutoff: if it runs for more than 15 seconds straight, break out
      if (millis() - startTime > 15000) {
        Serial.println("Safety Timeout: Stopping pump to prevent freeze.");
        break;
      }
    }
  }

  Serial.println("Status: Soil is WET (or timeout reached). Pump is OFF.");
  digitalWrite(relayPin, HIGH);  
  
  delay(2000); // Check moisture level every 2 seconds when everything is stable
}