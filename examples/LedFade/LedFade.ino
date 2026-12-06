#include <GammaCorrectionLib.h>

// External LED: PWM pin -> 330-ohm resistor -> LED anode; cathode -> GND.
// Pin selection is for Uno, NodeMCU, and the original ESP32 Dev Module.
#if defined(ARDUINO_ARCH_ESP32)
const uint8_t ledPin = 25;
#elif defined(ARDUINO_ARCH_ESP8266)
const uint8_t ledPin = 5; // GPIO5, labelled D1 on NodeMCU.
#else
const uint8_t ledPin = 9; // Uno PWM pin.
#endif

uint8_t brightness = 0;
bool rising = true;
unsigned long previousUpdate = 0;

void setup()
{
  pinMode(ledPin, OUTPUT);
#if defined(ARDUINO_ARCH_ESP8266)
  analogWriteRange(255); // The library returns an 8-bit PWM value.
#endif
  analogWrite(ledPin, 0);
}

void loop()
{
  const unsigned long now = millis();
  if (now - previousUpdate < 15) return;
  previousUpdate = now;

  if (rising)
  {
    ++brightness;
    if (brightness == 255) rising = false;
  }
  else
  {
    --brightness;
    if (brightness == 0) rising = true;
  }
  analogWrite(ledPin, GammaCorrection::CorrectTable8(brightness));
  // Other application work can run here; no delay() is required.
}
