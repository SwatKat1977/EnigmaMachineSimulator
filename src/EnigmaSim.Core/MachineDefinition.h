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
#ifndef MACHINEDEFINITION_H_
#define MACHINEDEFINITION_H_
#include <cstddef>
#include <string>
#include <vector>
#include "Alphabet.h"
#include "ReflectorDefinition.h"
#include "RotorDefinition.h"

namespace enigmasim {

/**
 * @struct MachineDefinition
 *
 * @brief Describes one model of Enigma machine and the parts it accepts.
 *
 * This is data only: it lists what may be chosen, not what has been chosen.
 * The pointers refer to definitions and alphabets owned elsewhere, which must
 * outlive this object.
 */
struct MachineDefinition {
    /// The name of the model, for example "Enigma I".
    std::string name;

    /// The symbols on the machine's keyboard and rotors.
    const Alphabet* alphabet = nullptr;

    /**
     * @brief The rotors valid in each slot.
     *
     * One list per slot, left to right as on a key sheet, so the number of
     * lists is the number of rotors the machine takes.
     */
    std::vector<std::vector<const RotorDefinition*>> slots;

    /// The reflectors that can be fitted.
    std::vector<const ReflectorDefinition*> reflectors;

    /// The most plugboard pairs allowed. Zero means there is no plugboard.
    std::size_t maxPlugPairs = 0;
};

}   // namespace enigmasim

#endif  // MACHINEDEFINITION_H_
