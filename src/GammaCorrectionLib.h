#ifndef ARDUINO_GAMMA_CORRECTION_LIB_H
#define ARDUINO_GAMMA_CORRECTION_LIB_H

#if defined(ARDUINO) && ARDUINO >= 100
#include "Arduino.h"
#else
#include "WProgram.h"
#endif

class GammaCorrection
{
public:
    // Both methods map brightness levels 0..255 to 8-bit PWM values.
    static uint8_t Correct8(uint8_t value);
    static uint8_t CorrectTable8(uint8_t value);
};

#endif
