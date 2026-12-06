#include "GammaCorrectionLib.h"
#include <cmath>
#include <cstdlib>
#include <iostream>

#define CHECK(condition) do { if (!(condition)) { \
  std::cerr << __LINE__ << ": " #condition "\n"; std::exit(1); } } while (false)

int main()
{
  int previousFormula = 0;
  int previousTable = 0;
  for (int input = 0; input <= 255; ++input)
  {
    const uint8_t level = static_cast<uint8_t>(input);
    const int formula = GammaCorrection::Correct8(level);
    const int table = GammaCorrection::CorrectTable8(level);
    const int reference = static_cast<int>(std::floor(255 * std::pow(input / 255.0, 2.8) + 0.5));
    // Independent signed, expanded polynomial: verify every original output.
    const int64_t x = input + 1;
    const int original = static_cast<int>((45 * x * x * x + 3488 * x * x - 136379 * x + 1305350) / 3722130);
    CHECK(formula == original);
    CHECK(table == reference);
    CHECK(std::abs(formula - table) <= 1);
    CHECK(formula >= previousFormula && table >= previousTable);
    CHECK(formula >= 0 && formula <= 255 && table >= 0 && table <= 255);
    previousFormula = formula;
    previousTable = table;
  }
  CHECK(GammaCorrection::Correct8(0) == 0);
  CHECK(GammaCorrection::CorrectTable8(0) == 0);
  CHECK(GammaCorrection::Correct8(255) == 255);
  CHECK(GammaCorrection::CorrectTable8(255) == 255);
  CHECK(GammaCorrection::Correct8(204) == 136);
  CHECK(GammaCorrection::CorrectTable8(204) == 137);
  std::cout << "All 256 inputs passed: gamma 2.8 reference, monotonicity, endpoints, and approximation error.\n";
}
