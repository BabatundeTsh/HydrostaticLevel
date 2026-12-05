# HydrostaticLevel

[![Version](https://img.shields.io/badge/version-1.0.0-blue.svg)](https://github.com/BabatundeTsh/HydrostasticLevel)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![Author](https://img.shields.io/badge/author-Babatunde%20Tsh-purple.svg)](https://github.com/BabatundeTsh)
[![Arduino](https://img.shields.io/badge/Arduino-MEGA%20%7C%20ESP32%20%7C%20STM32%20%7C%20RP2040-teal.svg)](https://www.arduino.cc)
[![Examples](https://img.shields.io/badge/All-functions-brightgreen.svg)](#-all-functions)


**HydrostaticLevel** is a lightweight Arduino library for interfacing with submersible hydrostatic pressure sensors to measure liquid pressure and determine liquid levels in tanks.

The library provides simple functions for measuring voltage, current, and calculating pressure from 4–20 mA pressure transmitters.

---

## Author

**Babatunde Tsh**

- 📧 Email: Babatunadg@gmail.com
- 🔗 GitHub: [BabatundeTsh](https://github.com/BabatundeTsh)
- 📦 Repository: [HydrostaticLevel](https://github.com/BabatundeTsh/HydrostaticLevel)

---

## Features

- ✅ Simple API for pressure sensor measurements.
- ✅ Supports 4–20 mA current-loop pressure sensors.
- ✅ Configurable ADC resolution and reference voltage.
- ✅ Adjustable shunt resistor value.
- ✅ Sample averaging for stable measurements.
- ✅ Pressure calculation using configurable sensor ranges.
- ✅ Reset functionality.

---

## Installation

### Arduino IDE (ZIP Installation)

1. Download the library as a ZIP file from the [GitHub repository](https://github.com/BabatundeTsh/HydrostaticLevel).
2. Open Arduino IDE.
3. Navigate to **Sketch → Include Library → Add .ZIP Library**.
4. Select the downloaded ZIP file.
5. The library is now ready to use.

### Manual Installation

1. Download or clone the repository.
2. Copy the `hydrostaticLevel` folder into your Arduino libraries directory.

| Operating System | Library Directory |
|---|---|
| Windows | `Documents/Arduino/libraries/` |
| macOS | `~/Documents/Arduino/libraries/` |
| Linux | `~/Arduino/libraries/` |

---

## Usage

### Basic Example

The following example demonstrates how to initialize a pressure sensor, configure its pressure range, and read voltage, current, and pressure measurements.

```cpp
#include <hydrostaticLevel.h>

// Create sensor object on analog pin A0
// Use 10 samples for averaging
hydrostaticLevel sensor(A0, 10);

void setup() {
    Serial.begin(9600);

    // Configure pressure range (minPressure, maxPressure)
    // Units: kPa
    sensor.setParam(0, 100);

    // Initialize sensor
    sensor.begin();
}

void loop() {
    float voltage  = sensor.readVolt();
    float current  = sensor.readCurr();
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
```

### Example Output

```text
Voltage: 1.25 V
Current: 5.00 mA
Pressure: 6.25 kPa
------------------------
Voltage: 2.50 V
Current: 10.00 mA
Pressure: 37.50 kPa
------------------------
```

*Note: The values above are illustrative examples.*

---

## API Reference

### Constructor

```cpp
hydrostaticLevel(int pin, int samples);
```

Creates a sensor object.

| Parameter | Type | Description |
|---|---|---|
| `pin` | `int` | Analog pin connected to the sensor signal |
| `samples` | `int` | Number of samples used for averaging |

### Configuration

#### `setParam()`

```cpp
void setParam(float minPress, float maxPress);
```

Configures the pressure measurement range of the sensor.

| Parameter | Type | Description |
|---|---|---|
| `minPress` | `float` | Minimum pressure at 4 mA |
| `maxPress` | `float` | Maximum pressure at 20 mA |

**Example:**

```cpp
sensor.setParam(0, 100);
```

This configures a sensor with a pressure range of 0–100 kPa.

### Initialization

#### `begin()`

```cpp
void begin();
```

Initializes the sensor. Call this function inside `setup()`.

**Example:**

```cpp
sensor.begin();
```

### Measurement Functions

| Method | Return Type | Description |
|---|---|---|
| `readVolt()` | `float` | Returns measured voltage in volts (V). |
| `readCurr()` | `float` | Returns measured current in milliamps (mA). |
| `readPressure()` | `float` | Returns calculated pressure in kPa. |

**Example:**

```cpp
float voltage  = sensor.readVolt();
float current  = sensor.readCurr();
float pressure = sensor.readPressure();
```

### Reset

#### `reset()`

```cpp
void reset();
```

Resets the internal state of the sensor object.

**Example:**

```cpp
sensor.reset();
```

---

## Hardware Setup

The following diagram illustrates a basic connection between an Arduino board and a 4–20 mA submersible pressure transmitter using a 250 Ω shunt resistor.

```text
       ┌─────────────────┐
       │     Arduino    │
       │                 │
       │             A0  ├───────┬──────── Signal (+)
       │                 │       │
       │            GND  ├───────┼──────── GND (-)
       │                 │       │
       │             5V  ├───────┼──────── VCC
       │                 │       │
       └─────────────────┘       │
                                 │
                           ┌─────┴─────┐
                           │   Shunt   │
                           │  Resistor │
                           │   250 Ω   │
                           └───────────┘
```

**Important:** The shunt resistor converts the sensor's 4–20 mA output current into a measurable voltage.

For a 250 Ω resistor:

- At 4 mA: 1.0 V
- At 20 mA: 5.0 V

Ensure that the resulting voltage does not exceed the maximum permitted analog input voltage of your Arduino board. Use an appropriate shunt resistance and supply arrangement for your sensor.

---

## Compatibility

| Parameter | Supported Configuration |
|---|---|
| Arduino Architecture | All architectures (`architectures=*`) |
| Sensor Type | Submersible hydrostatic pressure sensors |
| Output Signal | 4–20 mA |
| Measurement | Voltage, current and pressure |

---

## Dependencies

- Arduino Core Library: `Arduino.h`

No additional external libraries are required.

---

## Version History

### v1.0.0

Initial release.

- Basic pressure measurement functionality.
- 4–20 mA current-loop sensor support.
- Configurable pressure range.
- Sample averaging support.
- Voltage and current measurement functions.
- Sensor reset functionality.

---

## Contributing

Contributions are welcome! If you have suggestions, improvements, or bug fixes, feel free to submit a Pull Request.

1. Fork the repository.
2. Create your feature branch:

   ```bash
   git checkout -b feature/AmazingFeature
   ```

3. Commit your changes:

   ```bash
   git commit -m "Add some AmazingFeature"
   ```

4. Push to your branch:

   ```bash
   git push origin feature/AmazingFeature
   ```

5. Open a Pull Request.

---

## License

This project is licensed under the **MIT License**.

See the [LICENSE](LICENSE) file for details.

---

## Support

If you encounter any issues, have questions, or want to contribute:

- Open an issue on [GitHub](https://github.com/BabatundeTsh/HydrostaticLevel/issues).
- Contact the author: **Babatunadg@gmail.com**

---

<p align="center">
  Made with ❤️ by <strong>Babatunde Tsh</strong>
</p>
