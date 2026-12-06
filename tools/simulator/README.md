# GammaCorrection desktop simulator

This program compiles the real library with a minimal Arduino flash-memory shim.
It generates the README banner, all 256 samples of both correction curves, an
animated PWM-level preview, and an external-LED wiring diagram. No Arduino board
or Python packages are needed. The animation shows PWM duty, not a calibrated
prediction of human vision, LED output, or monitor brightness.

Run from the repository root with CMake 3.16+ and a C++11 compiler:

```sh
cmake -S tools/simulator -B build/simulator -DCMAKE_BUILD_TYPE=Release
cmake --build build/simulator --config Release
```

On Linux/macOS:

```sh
./build/simulator/gamma_simulator docs/images
```

On Windows with Visual Studio:

```powershell
.\build\simulator\Release\gamma_simulator.exe docs/images
```

Create the destination directory first if generating to a different location.
The host shim does not validate Harvard-memory access on AVR: compile the real
Arduino examples as well. See the root README for the native regression tests.
