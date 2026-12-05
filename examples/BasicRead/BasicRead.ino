
/*
Aurthor - Babatunde Tunasha
Basic example to read sensor parameters
*/

#include <HydrostaticLevel.h>

HydrostaticPSensor PSensor = HydrostaticPSensor(PA4, 100);  //adcpin, samples

unsigned long 
previousMillis=0,
FpreviousMillis=0;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);  // serial debug
  PSensor.begin();
  PSensor.setParam(0, 400); // set  min pressure 0, max pressure 400 based on your sensor
}

void loop() {
  // put your main code here, to run repeatedly:
  float pressure  = PSensor.readPressure();
  float volt      = PSensor.readVolt();
  float curr      = PSensor.readCurr();
  //void  reset        ();  // resets all readings to zero

  if (millis() - previousMillis >= 1000) {  // prints values every 1000ms = 1s
    Serial.println("volt "       + String(volt));
    Serial.println("curr "       + String(curr, 4));
    Serial.println("pressure "   + String(pressure, 2));
    Serial.println("Filteredpressure "   + String(filtered_value, 2));
    previousMillis = millis();
  }
}
