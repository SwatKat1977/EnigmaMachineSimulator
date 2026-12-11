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

### Web UI

You need [Emscripten](https://emscripten.org/docs/getting_started/downloads.html),
CMake and [Ninja](https://ninja-build.org/). With the Emscripten environment
active, run:

```sh
emcmake cmake -S . -B build/web -G Ninja
cmake --build build/web
```

Then open `build/web/site/index.html` in a browser.

On Windows, Visual Studio includes Ninja: run the commands from *Developer
PowerShell for VS* after running `emsdk_env.ps1` from your Emscripten folder.

#### One-off setup (Windows)

Install Emscripten, in a folder outside this repository:

```powershell
git clone https://github.com/emscripten-core/emsdk.git
cd emsdk
.\emsdk.bat install latest
.\emsdk.bat activate latest
```

If CMake reports that it cannot find Ninja, add this to the end of the
`emcmake` command:

```text
"-DCMAKE_MAKE_PROGRAM=C:/Program Files/Microsoft Visual Studio/18/Community/Common7/IDE/CommonExtensions/Microsoft/CMake/Ninja/ninja.exe"
```

That path is for Visual Studio Community in its default location. Change it to
wherever Visual Studio is installed on your machine, as the version number and
edition may differ.

### Layout

- `src/EnigmaSim.Core`: the machine logic, built as a static library.
- `src/EnigmaSim.Demo`: a console program that demonstrates it.
- `src/EnigmaSim.Web`: the web page and its link to the C++ code.
- `src/EnigmaSim.Core.Tests`: unit tests, using doctest.

Code style is checked with cpplint (`lint.bat`).
