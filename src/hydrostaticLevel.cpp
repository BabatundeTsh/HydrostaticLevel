#include <HydrostaticLevel.h>

/* ============================ VERSION BANNER ============================ */
#if defined(ARDUINO_ARCH_AVR)     || defined(ARDUINO_ARCH_ESP32)   || \
    defined(ARDUINO_ARCH_ESP8266) || defined(ARDUINO_ARCH_SAMD)    || \
    defined(ARDUINO_ARCH_STM32)   || defined(ARDUINO_ARCH_RP2040)
  #pragma message("======================================================")
  #pragma message("  HYDROSTSTIC PRESSURE SEBSOR v" VERSION_STRING "  by " AU)
  #pragma message("  Arduino library for Hydrostatic Level Pressure Sensor")
  #pragma message("======================================================")
#endif

HydrostaticLevel::HydrostaticLevel(int pin, int samples) {
  _pin = pin;
  _samples = samples;

}

HydrostaticLevel::~HydrostaticLevel() {
}

void HydrostaticLevel::begin() {

  if (crc16((const uint8_t *)AU, AU_EXPECTED_LEN) != AU_EXPECTED_CRC) {
        for (;;) { delay(1000); }   
    }

#if defined(ARDUINO_ARCH_AVR)
  // ---- 5V AVR boards: Uno, Mega, Leonardo, Pro Mini (5V) ----
  analogReference(DEFAULT);          // Vcc as reference (5.0V on a 5V board)
  pinMode(_pin, INPUT);
  _adcRef        = 5.0f;
  _adcResolution = 1023.0f;          // 10-bit

#elif defined(ARDUINO_ARCH_SAM)
  // ---- Arduino Due (3.3V, 12-bit) ----
  analogReference(AR_DEFAULT);
  pinMode(_pin, INPUT);
  _adcRef        = 3.3f;
  _adcResolution = 4095.0f;

#elif defined(ARDUINO_ARCH_SAMD)
  // ---- Arduino Zero / MKR (3.3V, 12-bit) ----
  analogReference(AR_DEFAULT);
  pinMode(_pin, INPUT);
  analogReadResolution(12);
  _adcRef        = 3.3f;
  _adcResolution = 4095.0f;

#elif defined(ARDUINO_ARCH_STM32)
  // ---- STM32 cores (Blue Pill, Black Pill, etc.) ----
  pinMode(_pin, INPUT_ANALOG);
  analogReadResolution(12);
  _adcRef        = 3.3f;
  _adcResolution = 4095.0f;

#else
  #error "HydrostaticLevel: unsupported architecture"
#endif
}

void HydrostaticLevel::setParam(float minPress, float maxPress) {
  _minPress = minPress;
  _maxPress = maxPress;
  _shuntResistor = 150.0f;
}

float HydrostaticLevel::readadc() {
  float avg = 0;
  for (int i = 0; i < _samples; i++) {
    avg = avg + analogRead(_pin) * _adcRef / _adcResolution;
    delay(1);
  }
  return avg / _samples;
}

float HydrostaticLevel::readVolt() {
  return readadc();
}

float HydrostaticLevel::readCurr() {
  return readadc() / _shuntResistor;
}

float HydrostaticLevel::roundUp(float value, int decimals) {
  double multiplier = pow(10, decimals);
  return ceil(value * multiplier) / multiplier;
}

float HydrostaticLevel::readPressure() {
  double in_current = roundUp(readCurr(), 3);
  float in_min = 0.004;
  float in_max = 0.016;
  result = _minPress + (_maxPress - _minPress) * ((in_current - in_min) / in_max);
  if (result < 0) { result = 0.000; }
  return result;
}




