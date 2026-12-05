# HydrostaticLevel

https://img.shields.io/badge/Arduino-Library-blue.svg
https://img.shields.io/badge/version-1.0.0-green.svg
https://img.shields.io/badge/license-MIT-blue.svg

An Arduino library for submersible level pressure sensors that calculates pressure and liquid level in tanks.

Author
Babatunde Tsh
📧 Babatunadg@gmail.com
🔗 GitHub Repository

Description
HydrostaticLevel is a lightweight Arduino library designed for interfacing with submersible pressure sensors used to measure liquid levels in tanks. It provides easy-to-use functions for reading voltage, current, and calculating pressure and liquid level.

Features
✅ Simple API for pressure sensor readings

✅ Supports 4-20mA current loop sensors

✅ Configurable ADC resolution and reference voltage

✅ Adjustable shunt resistor value

✅ Sample averaging for stable readings

✅ Reset functionality

Installation
Arduino IDE (Manual)
Download the library as a ZIP file from GitHub

In Arduino IDE: Sketch → Include Library → Add .ZIP Library

Select the downloaded ZIP file

Manual Installation
Download or clone the repository

Copy the hydrostaticLevel folder to your Arduino libraries directory:

Windows: Documents/Arduino/libraries/

macOS: ~/Documents/Arduino/libraries/

Linux: ~/Arduino/libraries/

Usage
Basic Example
cpp
#include <hydrostaticLevel.h>

// Create sensor object on analog pin A0 with 10 samples for averaging
hydrostaticLevel sensor(A0, 10);

void setup() {
  Serial.begin(9600);
  
  // Set pressure range (minPressure, maxPressure) in kPa
  sensor.setParam(0, 100);
  
  // Initialize sensor
  sensor.begin();
}

void loop() {
  float voltage = sensor.readVolt();
  float current = sensor.readCurr();
  float pressure = sensor.readPressure();
  
  Serial.print("Voltage: ");
  Serial.print(voltage);
  Serial.println(" V");
  
  Serial.print("Current: ");
  Serial.print(current);
  Serial.println(" mA");
  
  Serial.print("Pressure: ");
  Serial.print(pressure);
  Serial.println(" kPa");
  
  Serial.println("------------------------");
  delay(1000);
}
API Reference
Constructor
cpp
hydrostaticLevel(int pin, int samples);
Parameter	Type	Description
pin	int	Analog pin connected to the sensor
samples	int	Number of samples for averaging
Methods
void setParam(float minPress, float maxPress)
Sets the pressure range for the sensor.

Parameter	Type	Description
minPress	float	Minimum pressure value (at 4mA)
maxPress	float	Maximum pressure value (at 20mA)
void begin()
Initializes the sensor. Call this in setup().

float readVolt()
Returns the measured voltage in volts.

float readCurr()
Returns the measured current in milliamps (mA).

float readPressure()
Returns the calculated pressure based on the configured range.

void reset()
Resets the internal state of the sensor object.

Hardware Setup
text
┌─────────────┐         ┌──────────────┐
│   Arduino   │         │   Pressure   │
│             │         │    Sensor    │
│         A0  ├────┬────┤ Signal (+)   │
│             │    │    │              │
│        GND  ├────┼────┤ GND (-)      │
│             │    │    │              │
│        5V   ├────┼────┤ VCC          │
└─────────────┘    │    └──────────────┘
                   │
              ┌────┴────┐
              │  Shunt  │
              │ Resistor│
              │  (250Ω) │
              └─────────┘
Compatibility
Arduino Board: All architectures (architectures=*)

Sensor Type: Submersible level pressure sensors (4-20mA output)

Dependencies
Arduino Core Library (<Arduino.h>)

Version History
v1.0.0
Initial release

Basic pressure and level measurement functionality

Sample averaging support

Contributing
Contributions are welcome! Please feel free to submit a Pull Request.

Fork the repository

Create your feature branch (git checkout -b feature/AmazingFeature)

Commit your changes (git commit -m 'Add some AmazingFeature')

Push to the branch (git push origin feature/AmazingFeature)

Open a Pull Request

License
This project is licensed under the MIT License - see the LICENSE file for details.

Support
If you encounter any issues or have questions:

Open an issue on GitHub

Contact the author: Babatunadg@gmail.com

Made with ❤️ by Babatunde Tsh

