#include <GammaCorrectionLib.h>

// Open Serial Plotter at 115200 baud. No external hardware is needed.
uint8_t brightness = 0;
unsigned long previousUpdate = 0;

void setup()
{
  Serial.begin(115200);
}

void loop()
{
  const unsigned long now = millis();
  if (now - previousUpdate < 20) return;
  previousUpdate = now;
  Serial.print("Input:");
  Serial.print(brightness);
  Serial.print("\tCorrected:");
  Serial.println(GammaCorrection::CorrectTable8(brightness));
  ++brightness; // Unsigned wrap starts the next ramp at zero.
}
