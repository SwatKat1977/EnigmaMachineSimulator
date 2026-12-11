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
#ifndef REFLECTORDEFINITION_H_
#define REFLECTORDEFINITION_H_
#include <string>

namespace enigmasim {

/**
 * @struct ReflectorDefinition
 *
 * @brief Stores the name and wiring of an Enigma reflector.
 */
struct ReflectorDefinition {
    /// The name used to choose the reflector, for example "B".
    std::string name;

    /**
     * @brief The electrical wiring of the reflector.
     *
     * Each character is the output for the alphabet symbol at the same place.
     * The symbols are wired in pairs, so none maps to itself.
     */
    std::u32string wiring;
};

}   // namespace enigmasim

#endif  // REFLECTORDEFINITION_H_
