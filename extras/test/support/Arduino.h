#ifndef GAMMA_TEST_ARDUINO_H
#define GAMMA_TEST_ARDUINO_H
#include <cstdint>
#define PROGMEM
inline uint8_t pgm_read_byte(const uint8_t* address) { return *address; }
#endif
