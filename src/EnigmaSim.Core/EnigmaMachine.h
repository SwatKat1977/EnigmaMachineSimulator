/*
This source file is part of EnigmaMachineSimulator
For the latest info, see https://github.com/SwatKat1977/EnigmaMachineSimulator

Copyright 2024-2026 SwatKat1977

This program is free software : you can redistribute it and /or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.If not, see < https://www.gnu.org/licenses/>.
*/
#ifndef ENIGMAMACHINE_H_
#define ENIGMAMACHINE_H_
#include <cstddef>
#include <vector>
#include "CommonDataTypes.h"
#include "Plugboard.h"
#include "Reflector.h"
#include "Rotor.h"

namespace enigmasim {

/// Thrown when an Enigma machine is configured incorrectly.
class EnigmaMachineException : public EnigmaSimBaseException {
 public:
    using EnigmaSimBaseException::EnigmaSimBaseException;
};

/**
 * @class EnigmaMachine
 * @brief Combines a plugboard, rotors and a reflector into a working machine.
 *
 * Works on alphabet positions. Each call to Encode steps the rotors, using
 * the double-stepping behaviour of the real machine, then passes the signal
 * through the plugboard, rotors, reflector and back.
 */
class EnigmaMachine {
 public:
    EnigmaMachine(std::vector<Rotor> rotors,   // left to right
        Reflector reflector,
        Plugboard plugboard);

    std::size_t Encode(std::size_t index);

    void SetRotorPosition(std::size_t rotor, std::size_t index);

    std::size_t GetRotorPosition(std::size_t rotor) const;

    void SetRingSetting(std::size_t rotor, std::size_t ringSetting);

    std::size_t GetRingSetting(std::size_t rotor) const;

    Plugboard& GetPlugboard();

    const Plugboard& GetPlugboard() const;

 private:
    /// Rotors, ordered left to right as on a key sheet.
    std::vector<Rotor> rotors_;

    /// The reflector.
    Reflector reflector_;

    /// The plugboard, used on the way in and out.
    Plugboard plugboard_;

    void StepRotors();
};

}   // namespace enigmasim

#endif  // ENIGMAMACHINE_H_
