# EnigmaMachineSimulator

Simulator for the famous Enigma Machine, written in C++20.

## Current Status

**9th Dec 2026**\
The machine logic is working: rotors (with notches and ring settings),
reflectors, plugboard and correct double stepping. It decrypts the 1941
Barbarossa message. A user interface is still to come.

## Building

Open `src/EnigmaSim.slnx` in Visual Studio and build the x64 configuration.

- `src/EnigmaSim.Core`: the machine logic.
- `src/EnigmaSim.Core.Tests`: unit tests, using doctest.

Code style is checked with cpplint (`lint.bat`).
