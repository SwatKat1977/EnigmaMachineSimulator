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
#ifndef ROTORDEFINITION_H_
#define ROTORDEFINITION_H_
#include <string>

namespace enigmasim {

/**
 * @struct RotorDefinition
 *
 * @brief Stores the wiring configuration and turnover notches of an Enigma
 * rotor.
 *
 * Represents the static configuration of an Enigma machine rotor.
 *
 * The wiring defines the electrical substitution performed by the rotor,
 * while the notches determine the positions at which the rotor causes
 * the adjacent rotor to advance.
 *
 * Character data is stored using UTF-32 strings to support the complete
 * range of Unicode code points.
 */
struct RotorDefinition {
    /// The name used to choose the rotor, for example "III" or "Beta".
    std::string name;

    /**
     * @brief The electrical wiring configuration of the rotor.
     *
     * Each character represents the output contact corresponding to
     * an input character at that position.
     */
    std::u32string wiring;

    /**
     * @brief The turnover notch positions of the rotor.
     *
     * Contains the character positions at which the rotor causes
     * the adjacent rotor to advance during rotation.
     *
     * A rotor may have one or more turnover notches, depending on
     * its configuration.
     */
    std::u32string notches;
};

}   // namespace enigmasim

#endif  // ROTORDEFINITION_H_
