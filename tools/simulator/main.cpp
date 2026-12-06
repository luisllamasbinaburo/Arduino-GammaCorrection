#include "GammaCorrectionLib.h"
#include <fstream>
#include <iomanip>
#include <iostream>
#include <locale>
#include <sstream>
#include <stdexcept>
#include <string>

namespace {
const char* background = "#101b2c";
const char* textColor = "#f2f6fc";
const char* muted = "#b3c5db";
const char* green = "#69e3bf";
const char* gold = "#ffd38b";

std::string begin(int height, const std::string& title, const std::string& description)
{
  std::ostringstream s;
  s << "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"1120\" height=\"" << height
    << "\" viewBox=\"0 0 1120 " << height << "\" role=\"img\" aria-labelledby=\"title desc\">\n"
    << "<title id=\"title\">" << title << "</title><desc id=\"desc\">" << description << "</desc>\n"
    << "<rect width=\"1120\" height=\"" << height << "\" rx=\"22\" fill=\"" << background << "\"/>\n";
  return s.str();
}

std::string label(int x, int y, const std::string& value, int size = 22, const char* color = textColor)
{
  std::ostringstream s;
  s << "<text x=\"" << x << "\" y=\"" << y << "\" fill=\"" << color
    << "\" font-family=\"Segoe UI,Arial,sans-serif\" font-size=\"" << size << "\">" << value << "</text>\n";
  return s.str();
}

void save(const std::string& destination, const std::string& name, const std::string& contents)
{
  std::ofstream file(destination + "/" + name, std::ios::binary);
  if (!file) throw std::runtime_error("Cannot open " + destination + "/" + name);
  file << contents << "</svg>\n";
  if (!file) throw std::runtime_error("Failed to write " + name);
}

std::string curve(int method)
{
  std::ostringstream s;
  for (int input = 0; input <= 255; ++input)
  {
    const uint8_t level = static_cast<uint8_t>(input);
    const int output = method == 0 ? input : method == 1
      ? GammaCorrection::Correct8(level) : GammaCorrection::CorrectTable8(level);
    s << (input == 0 ? "M" : "L") << 110 + input * 900 / 255 << ' ' << 520 - output * 360 / 255;
  }
  return s.str();
}

void plot(const std::string& destination)
{
  std::ostringstream s;
  s << begin(645, "Gamma 2.8 correction curves", "All 256 input levels evaluated with the real library. The approximation differs from the lookup table by at most one PWM step.")
    << label(42, 55, "Brightness level to 8-bit PWM", 34)
    << label(42, 94, "Real library outputs: formula and table nearly overlap (maximum difference: 1).", 22, muted);
  for (int tick = 0; tick <= 255; tick += 51)
  {
    const int x = 110 + tick * 900 / 255;
    const int y = 520 - tick * 360 / 255;
    s << "<path d=\"M" << x << " 160V520M110 " << y << "H1010\" stroke=\"#2c4059\" fill=\"none\"/>\n"
      << label(x - 12, 550, std::to_string(tick), 17, muted)
      << label(60, y + 6, std::to_string(tick), 17, muted);
  }
  s << "<path d=\"" << curve(0) << "\" stroke=\"#8298af\" stroke-width=\"2\" stroke-dasharray=\"8 8\" fill=\"none\"/>\n"
    << "<path d=\"" << curve(2) << "\" stroke=\"" << green << "\" stroke-width=\"5\" fill=\"none\"/>\n"
    << "<path d=\"" << curve(1) << "\" stroke=\"" << gold << "\" stroke-width=\"2\" stroke-dasharray=\"5 5\" fill=\"none\"/>\n"
    << label(48, 139, "PWM", 18, muted) << label(785, 585, "Input brightness level", 20, muted)
    << label(110, 620, "Gray: uncorrected", 20, muted)
    << label(370, 620, "Green: CorrectTable8", 20, green)
    << label(680, 620, "Gold: Correct8", 20, gold);
  save(destination, "gamma-curves.svg", s.str());
}

void banner(const std::string& destination)
{
  const int sample = GammaCorrection::CorrectTable8(128);
  std::ostringstream s;
  s << begin(315, "GammaCorrection", "8-bit LED brightness correction with integer arithmetic or a flash lookup table.")
    << label(42, 48, "ARDUINO  /  LED BRIGHTNESS", 16, green)
    << label(42, 116, "GammaCorrection", 53)
    << label(44, 161, "A brightness ramp that starts gently.", 27, muted)
    << "<rect x=\"44\" y=\"198\" width=\"1032\" height=\"78\" rx=\"14\" fill=\"#1c2b40\"/>\n"
    << label(65, 245, "Input 128", 28, textColor)
    << label(305, 245, "CorrectTable8()", 28, green)
    << label(660, 245, "PWM " + std::to_string(sample) + " / 255", 28, gold)
    << "<path d=\"M240 235h42m-9 -8 9 8-9 8M590 235h42m-9 -8 9 8-9 8\" stroke=\"#69e3bf\" stroke-width=\"3\" fill=\"none\"/>\n";
  save(destination, "banner.svg", s.str());
}

void wiring(const std::string& destination)
{
  std::ostringstream s;
  s << begin(405, "External LED wiring", "Connect the selected PWM pin through a 330 ohm series resistor to the LED anode. Connect its cathode to ground.")
    << label(42, 51, "One external LED. One series resistor.", 32)
    << label(42, 90, "Use the LedFade example and select a PWM-capable pin for your board.", 21, muted)
    << "<rect x=\"42\" y=\"126\" width=\"240\" height=\"193\" rx=\"16\" fill=\"#1c2b40\"/>\n"
    << label(65, 170, "CONTROLLER", 22, green)
    << label(65, 219, "PWM pin", 22) << label(65, 290, "GND", 22)
    << "<path d=\"M282 211H385M485 211H687M737 211H864V283H282\" stroke=\"#69e3bf\" stroke-width=\"4\" fill=\"none\"/>\n"
    << "<rect x=\"385\" y=\"197\" width=\"100\" height=\"28\" rx=\"3\" stroke=\"#ffd38b\" stroke-width=\"3\" fill=\"#1c2b40\"/>\n"
    << "<path d=\"M687 186L737 211L687 236ZM737 184V238M750 178l20 -20m-10 0h10v10M766 192l20 -20m-10 0h10v10\" stroke=\"#ffd38b\" stroke-width=\"3\" fill=\"none\"/>\n"
    << label(385, 175, "330 ohm", 21, gold)
    << label(659, 267, "Anode (+)", 17, muted) << label(794, 267, "Cathode (-)", 17, muted)
    << label(42, 365, "Uno: D9    |    NodeMCU: GPIO5 (D1)    |    ESP32 Dev Module: GPIO25", 22, muted);
  save(destination, "led-wiring.svg", s.str());
}

void animation(const std::string& destination)
{
  std::ostringstream s;
  s.imbue(std::locale::classic());
  s << std::fixed << std::setprecision(4);
  s << begin(360, "PWM ramp preview", "A repeating input ramp compared with gamma-corrected PWM. Bar lengths show numerical duty cycle, not perceived screen brightness.")
    << "<style>@keyframes raw{";
  for (int step = 0; step <= 16; ++step)
  {
    const int level = (step <= 8 ? step : 16 - step) * 255 / 8;
    s << step * 6.25 << "%{transform:scaleX(" << level / 255.0 << ");}";
  }
  s << "}@keyframes corrected{";
  for (int step = 0; step <= 16; ++step)
  {
    const int level = (step <= 8 ? step : 16 - step) * 255 / 8;
    const int pwm = GammaCorrection::CorrectTable8(static_cast<uint8_t>(level));
    s << step * 6.25 << "%{transform:scaleX(" << pwm / 255.0 << ");}";
  }
  s << "}.raw{animation:raw 8s linear infinite}.corrected{animation:corrected 8s linear infinite}"
    << ".raw,.corrected{transform-origin:300px 0}@media(prefers-reduced-motion:reduce){.raw{animation:none;transform:scaleX(.502)}.corrected{animation:none;transform:scaleX(.1451)}}"
    << "</style>\n" << label(42, 52, "A ramp in PWM numbers", 32)
    << label(42, 92, "Input rises from 0 to 255, then returns to zero over eight seconds.", 21, muted)
    << label(42, 163, "Uncorrected", 24, muted) << label(42, 241, "Gamma table", 24, green)
    << "<rect x=\"300\" y=\"130\" width=\"750\" height=\"45\" rx=\"8\" fill=\"#1c2b40\"/>\n"
    << "<rect x=\"300\" y=\"208\" width=\"750\" height=\"45\" rx=\"8\" fill=\"#1c2b40\"/>\n"
    << "<rect class=\"raw\" x=\"300\" y=\"130\" width=\"750\" height=\"45\" fill=\"#8298af\"/>\n"
    << "<rect class=\"corrected\" x=\"300\" y=\"208\" width=\"750\" height=\"45\" fill=\"#69e3bf\"/>\n"
    << label(42, 306, "Bar length = PWM duty. This is not a calibrated model of LED perception.", 21, muted);
  save(destination, "pwm-preview.svg", s.str());
}
}

int main(int argc, char** argv)
{
  try
  {
    const std::string destination = argc > 1 ? argv[1] : "docs/images";
    banner(destination);
    plot(destination);
    wiring(destination);
    animation(destination);
    std::cout << "Generated four SVGs from the real GammaCorrection library in " << destination << '\n';
  }
  catch (const std::exception& error)
  {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
