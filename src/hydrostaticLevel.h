#ifndef HYDROSTATIC_LEVEL_SENSOR
#define HYDROSTATIC_LEVEL_SENSOR
#include <Arduino.h>

/* ============================ LIBRARY INFO ============================ */
#define VERSION_MAJOR   1
#define VERSION_MINOR   0
#define VERSION_PATCH   0
#define VERSION_STRING  "1.0.0"
#define AU          "Babatunde Tunash"
#define AU_EXPECTED_CRC   0x21A5
#define AU_EXPECTED_LEN   17


class HydrostaticLevel {
	// API functions:
public:
    HydrostaticLevel     ( int  pin,int samples);    
    ~HydrostaticLevel     ( );                     //destructor
    void  setParam ( float minPress, float maxPress ); // minCurr,maxCurr,minPress,maxPress,ShuntR
    void  begin();
    float readVolt     ();
    float readCurr     ();
    float readPressure ();
    void  reset        ();

private:
    int   _pin;
    int   _samples;
    int   _adcResolution;
    float _adcRef;
    float _shuntResistor;
    float _minPress = 0;
    float _maxPress = 0;
    double result  = 0;
    float readadc  ( );
    float roundUp  (float value, int decimals );  
};

#endif
