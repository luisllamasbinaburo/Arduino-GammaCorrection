#include <GammaCorrectionLib.h>

void setup()
{
  Serial.begin(115200);
}

void loop()
{
  // Repeat the full comparison so a newly opened Serial Plotter sees every level.
  for (int input = 0; input <= 255; ++input)
  {
    const uint8_t level = static_cast<uint8_t>(input);
    Serial.print("Input:");
    Serial.print(input);
    Serial.print("\tFormula:");
    Serial.print(GammaCorrection::Correct8(level));
    Serial.print("\tTable:");
    Serial.println(GammaCorrection::CorrectTable8(level));
    delay(20); // This serial demonstration deliberately paces the plot.
  }
}
