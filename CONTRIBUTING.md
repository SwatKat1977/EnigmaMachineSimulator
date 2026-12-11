# Contributing

Thanks for your interest in EnigmaMachineSimulator. Bug reports, ideas and pull
requests are all welcome. Please follow the
[code of conduct](CODE_OF_CONDUCT.md).

## Reporting bugs and suggesting features

Open an issue using the bug report or feature request template. For a wrong
encryption result, include the machine, rotors, reflector, ring settings, start
positions, plug pairs, input, and the output you expected.

Report security problems as described in the [security policy](SECURITY.md),
not in a public issue.

## Building and testing

1. Open `src/EnigmaSim.slnx` in Visual Studio.
2. Build the x64 configuration.
3. Run the `EnigmaSim.Core.Tests` project. All tests must pass.
4. Run `lint.bat` (needs [cpplint](https://github.com/cpplint/cpplint)). It
   should report no errors.

## Code guidelines

- C++20, checked with cpplint.
- Machine logic goes in `src/EnigmaSim.Core`, with no user interface code.
- Document new classes and functions with a docstring.
- Add tests (using doctest) for new behaviour, in `src/EnigmaSim.Core.Tests`.
- Check any new rotor or reflector wiring against a published source, and say
  which one in your pull request.

## Pull requests

Create a branch from `main`, keep each pull request to one change, and fill in
the pull request template.

Contributions are licensed under the project's [GPL v3 licence](LICENSE).
