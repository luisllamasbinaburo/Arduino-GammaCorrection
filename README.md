# GammaCorrection

Map an 8-bit brightness level to LED PWM with an integer approximation or a flash lookup table.

![GammaCorrection: input brightness 128 maps to PWM 37](docs/images/banner.svg)

[![CI](https://github.com/luisllamasbinaburo/Arduino-GammaCorrection/actions/workflows/ci.yml/badge.svg)](https://github.com/luisllamasbinaburo/Arduino-GammaCorrection/actions/workflows/ci.yml)
[![License: Apache 2.0](https://img.shields.io/badge/license-Apache%202.0-blue.svg)](LICENSE)

A linear PWM ramp often looks uneven: the first few duty-cycle steps are easy to
notice, while changes near full brightness are harder to distinguish. GammaCorrection
maps your requested brightness level through a fixed gamma 2.8 curve, allocating
more of the input range to low PWM values.

- **Two static methods:** call the integer approximation or lookup table directly.
- **Eight-bit input and output:** both use values from 0 to 255.
- **Small, fixed storage:** the lookup table contains 256 bytes in flash; no heap allocation.
- **No extra dependencies:** use the Arduino core and a PWM-capable output.
- **Compatible API:** both original method names and correction outputs are preserved.

## Contents

- [Quick start](#quick-start)
- [Installation](#installation)
- [How it works](#how-it-works)
- [Choose a method](#choose-a-method)
- [Wiring and platforms](#wiring-and-platforms)
- [Examples](#examples)
- [API reference](#api-reference)
- [Limits](#limits)
- [Tests and simulator](#tests-and-simulator)
- [License](#license)

## Quick start

Use an Arduino Uno, an external LED, and a 330-ohm resistor. Connect pin 9 through
the resistor to the LED anode (long leg), and connect the cathode to GND.

```cpp
#include <GammaCorrectionLib.h>

const uint8_t ledPin = 9; // Arduino Uno PWM pin.

void setup()
{
  pinMode(ledPin, OUTPUT);
  analogWrite(ledPin, GammaCorrection::CorrectTable8(128)); // PWM = 37.
}

void loop()
{
}
```

This produces a constant dim light. Upload [LedFade](examples/LedFade/LedFade.ino)
for a repeating, non-blocking fade. No LED is needed for the serial plotting examples.

## Installation

In Arduino IDE Library Manager, search for **GammaCorrectionLib** to install the
published release. The repository may contain changes newer than that release;
see the [changelog](CHANGELOG.md).

Download the repository ZIP from GitHub. In Arduino IDE, choose
**Sketch > Include Library > Add .ZIP Library**, then select that ZIP. Include
`GammaCorrectionLib.h` and open the examples under **File > Examples > GammaCorrectionLib**.

For PlatformIO, add the repository to your existing environment:

```ini
lib_deps =
    https://github.com/luisllamasbinaburo/Arduino-GammaCorrection.git
```

## How it works

The table implements the rounded mapping:

```text
PWM = round(255 * (brightness / 255)^2.8)
```

This equation describes the table; the Arduino code does not calculate a floating-point
power. `Correct8()` uses an integer polynomial that differs from the table by at most
one PWM step over all 256 inputs.

![All 256 real outputs, compared with an uncorrected ramp](docs/images/gamma-curves.svg)

| Input brightness | Integer `Correct8()` | Table `CorrectTable8()` |
| --- | --- | --- |
| 0 | 0 | 0 |
| 64 | 5 | 5 |
| 128 | 37 | 37 |
| 192 | 115 | 115 |
| 204 | 136 | 137 |
| 255 | 255 | 255 |

Both mappings are monotonic: a higher input never produces a lower PWM value.
Several neighboring inputs map to the same output, especially near zero.

![Animated comparison of uncorrected and gamma-corrected PWM duty](docs/images/pwm-preview.svg)

The animation shows numerical PWM duty. LED characteristics, ambient light, and
human vision vary; the fixed curve is a useful starting point rather than a
calibrated brightness measurement.

## Choose a method

| Method | Implementation | Use it when |
| --- | --- | --- |
| `Correct8(value)` | 32-bit integer polynomial and division; no lookup-table read | You prefer arithmetic and can accept a difference of one PWM step. |
| `CorrectTable8(value)` | One flash read from a 256-byte table | You want the exact rounded gamma 2.8 mapping. |

Both methods preserve black (`0`) and full output (`255`). The best choice for code
size and speed depends on the board, compiler, and linker. No timing benchmark is
claimed. The native tests verify every possible input for both methods.

## Wiring and platforms

![External LED in series with a 330-ohm resistor between PWM and ground](docs/images/led-wiring.svg)

| Board used by examples and CI | `LedFade` PWM pin | Notes |
| --- | --- | --- |
| Arduino Uno / ATmega328P | D9 | Standard 8-bit `analogWrite()`. |
| NodeMCU 1.0 / ESP8266 | GPIO5 (D1) | Example explicitly selects `analogWriteRange(255)`. |
| Original ESP32 Dev Module | GPIO25 | Example uses the Arduino core's `analogWrite()` API. |

The library declares `architectures=*`; its correction functions do not access GPIO.
The CI compiles all examples for the three boards above. This checks compilation,
not physical hardware. Other boards need a compatible Arduino core. Select a PWM-capable
pin present on your board: GPIO25 is not available on every ESP32 variant.

Use a current-limiting resistor with a bare LED. For other LEDs, select a suitable
resistor from their specifications and the board's output voltage. The library
returns 8-bit values; configure an 8-bit PWM range or rescale the result when using
another resolution. Built-in LEDs may be active-low, requiring output inversion.

## Examples

| Example | What it demonstrates | Hardware |
| --- | --- | --- |
| [GammaCorrection](examples/GammaCorrection/GammaCorrection.ino) | Non-blocking serial ramp using the polynomial | USB serial only |
| [GammaCorrectionTable](examples/GammaCorrectionTable/GammaCorrectionTable.ino) | Non-blocking serial ramp using the table | USB serial only |
| [CompareMethods](examples/CompareMethods/CompareMethods.ino) | Plot input and both correction methods together | USB serial only |
| [LedFade](examples/LedFade/LedFade.ino) | Repeated gamma-corrected fade without `delay()` | External LED and resistor |

Open Serial Plotter at **115200 baud** for the first three examples. Their ramps
repeat, so opening the plot after startup still shows the entire curve. The LED
fade updates every 15 ms; a complete rise and fall takes approximately 7.65 seconds.

## API reference

Include `GammaCorrectionLib.h`. No constructor or initialization call is needed.

| Signature | Behavior |
| --- | --- |
| `static uint8_t GammaCorrection::Correct8(uint8_t value)` | Return the integer approximation for an input level from 0 to 255. |
| `static uint8_t GammaCorrection::CorrectTable8(uint8_t value)` | Return the rounded gamma 2.8 lookup value for an input level from 0 to 255. |

Both functions return a `uint8_t` from 0 to 255. They have no mutable state and
perform no dynamic allocation. They do not write to a pin; pass the result to your
PWM or LED driver separately.

## Limits

- The exponent is fixed; there is no runtime gamma parameter or inverse correction.
- Inputs outside 0 to 255 are converted to `uint8_t` before the function runs;
  they are not clamped. Validate or constrain wider values in your application.
- This is an 8-bit mapping, so repeated output levels are expected. It cannot
  increase the resolution of the PWM peripheral.
- Already gamma-corrected LED data generally should not be corrected a second time.
- Independent RGB channel correction is possible, but color balance, LED calibration,
  current limits, and PWM configuration remain the application's responsibility.

## Tests and simulator

Native tests compile the real library with a minimal Arduino flash-memory shim.
They check all 256 input levels against an independent gamma 2.8 reference, the
approximation error, monotonicity, endpoints, and the original polynomial outputs.
They do not emulate AVR flash-memory access or physical PWM signals.

```sh
cmake -S extras/test -B build/native -DCMAKE_BUILD_TYPE=Release
cmake --build build/native --config Release
ctest --test-dir build/native -C Release --output-on-failure
```

CMake 3.16+ and a C++11 compiler are required. On Windows, use an installed Visual
Studio C++ toolchain. CI runs native tests and diagram generation on Linux and Windows,
plus Arduino example compilation for Uno, NodeMCU, and ESP32 Dev Module.

The [desktop simulator](tools/simulator/README.md) compiles the same library to
regenerate the banner, curves, PWM animation, and wiring SVG in `docs/images`.
Every curve sample and animation keyframe comes from the real correction functions.
The assets include their own backgrounds for light and dark GitHub themes.

## License

[Apache License 2.0](LICENSE). Created by [Luis Llamas](https://www.luisllamas.es/).
See the [original article](https://www.luisllamas.es/libreria-arduino-GammaCorrection/)
for the library's original Spanish introduction. See [CHANGELOG.md](CHANGELOG.md)
for changes to the repository.
