# EnigmaMachineSimulator

Simulator for the famous Enigma Machine, written in C++20.

## Current Status

**9th Dec 2026**\
The machine logic is working: rotors (with notches and ring settings),
reflectors, plugboard and correct double stepping. It decrypts the 1941
Barbarossa message. A user interface is still to come.

## Building

### Windows

Open `src/EnigmaSim.slnx` in Visual Studio and build the x64 configuration.

### Linux

You need CMake 3.16 or later and a C++20 compiler.

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

`ctest --test-dir` needs CMake 3.20; on older versions, run
`build/enigmasim_tests` instead.

### Layout

- `src/EnigmaSim.Core`: the machine logic, built as a static library.
- `src/EnigmaSim.Demo`: a console program that demonstrates it.
- `src/EnigmaSim.Core.Tests`: unit tests, using doctest.

Code style is checked with cpplint (`lint.bat`).
