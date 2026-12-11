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
#ifndef MACHINEBUILDER_H_
#define MACHINEBUILDER_H_
#include <cstddef>
#include <string>
#include <vector>
#include "CommonDataTypes.h"
#include "EnigmaMachine.h"
#include "MachineDefinition.h"

namespace enigmasim {

/// Thrown when the chosen settings are not valid for a machine.
class MachineBuilderException : public EnigmaSimBaseException {
 public:
    using EnigmaSimBaseException::EnigmaSimBaseException;
};

/// The user's choices for setting up a machine, as on a key sheet.
struct MachineSettings {
    /// Rotor names, left to right, for example {"II", "IV", "V"}.
    std::vector<std::string> rotors;

    /// Reflector name, for example "B".
    std::string reflector;

    /// Zero-based ring setting for each rotor, left to right.
    std::vector<std::size_t> ringSettings;

    /// Zero-based start position for each rotor, left to right.
    std::vector<std::size_t> positions;

    /// Plugboard pairs, for example U"AV BS CG". May be empty.
    std::u32string plugPairs;
};

EnigmaMachine BuildMachine(const MachineDefinition& definition,
    const MachineSettings& settings);

}   // namespace enigmasim

#endif  // MACHINEBUILDER_H_
