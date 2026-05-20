#include "HX711.h"

// HX711 circuit wiring
const int LOADCELL_DOUT_PIN = 21;
const int LOADCELL_SCK_PIN = 22;

// Your specific calibration factor for the 1kg load cell
const float CALIBRATION_FACTOR = 1094.065; 

HX711 scale;

void setup() {
  Serial.begin(115200);
  delay(1000);
  
  Serial.println("Initializing 1kg Scale...");

  scale.begin(LOADCELL_DOUT_PIN, LOADCELL_SCK_PIN);
  
  // Apply the factor we just calculated
  scale.set_scale(CALIBRATION_FACTOR); 
  
  // Reset the scale to 0. 
  // IMPORTANT: Make sure the scale is empty when you power it on!
  scale.tare();                        

  Serial.println("Scale is ready! Place items");

}

void loop() {
  if (scale.is_ready()) {
    // Reads and averages 5 measurements for stability
    float weight = scale.get_units(5); 
    
    Serial.print("Weight: ");
    Serial.print(weight, 2);
    Serial.println(" g");    
  } else {
    Serial.println("Error: HX711 not detected.");
  }
  
  delay(500); 
}