Libraries Used: 

"HX711" by Bogdan Necula

Calibration code
```c++
#include "HX711.h"

// HX711 circuit wiring
const int LOADCELL_DOUT_PIN = 21;
const int LOADCELL_SCK_PIN = 22;

HX711 scale;

void setup() {
  Serial.begin(115200);
  delay(1000);
  
  Serial.println("HX711 Calibration Sketch");
  scale.begin(LOADCELL_DOUT_PIN, LOADCELL_SCK_PIN);
  
  Serial.println("Removing tare weight... Clear the scale.");
  scale.set_scale();
  scale.tare(); // Reset the scale to 0
  
  Serial.println("Tare done. Place your known weight on the scale.");
  delay(5000); // Gives you 5 seconds to put the weight on
  Serial.println("Now reading... look at the Serial Monitor.");
}

void loop() {
  if (scale.is_ready()) {
    long reading = scale.get_units(10);
    Serial.print("Raw Reading: ");
    Serial.println(reading);
    
    Serial.println("Calculate your calibration factor using this formula:");
    Serial.println("Calibration Factor = (Raw Reading) / (Actual Weight in grams/kg)");
    Serial.println("--------------------------------------------------");
    delay(2000);
  } else {
    Serial.println("HX711 not found.");
    delay(1000);
  }
}
```
