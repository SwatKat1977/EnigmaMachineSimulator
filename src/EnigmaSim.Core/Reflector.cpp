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
#include <string>
#include "Reflector.h"

namespace enigmasim {

/**
 * @brief Constructs a reflector from its wiring.
 *
 * The symbol at each place in the wiring is the output for the alphabet symbol
 * at the same place. The wiring must join the symbols in pairs, so that no
 * symbol maps to itself.
 *
 * @param alphabet The set of symbols used by the machine.
 * @param wiring The output symbol for each symbol of the alphabet, in order.
 *
 * @throws ReflectorException If the wiring is the wrong length, contains an
 *         unknown or duplicate symbol, maps a symbol to itself or is not made
 *         up of pairs.
 */
Reflector::Reflector(const Alphabet& alphabet, const std::u32string& wiring) {
    // Verify that the wiring length matches the alphabet size.
    if (alphabet.Size() != wiring.size()) {
        throw ReflectorException(
            "Reflector wiring must match alphabet length.");
    }

    wiring_.resize(alphabet.Size());

    for (std::size_t i = 0; i < wiring.size(); ++i) {
        char32_t character = wiring[i];

        // Check if the character is in the alphabet
        if (!alphabet.Contains(character)) {
            throw ReflectorException(
                "Reflector wiring contains invalid character.");
        }

        // Check for duplicate characters
        for (std::size_t j = 0; j < i; ++j) {
            if (wiring[j] == character) {
                throw ReflectorException(
                    "Reflector wiring contains duplicate characters.");
            }
        }

        wiring_[i] = alphabet.ToIndex(character);
    }

    // Check a letter can't reflect back to itself.
    for (std::size_t i = 0; i < wiring_.size(); ++i) {
        if (wiring_[i] == i) {
            throw ReflectorException("Reflector maps a letter to itself.");
        }

        // Check if A gives Y, then Y must give A.
        if (wiring_[wiring_[i]] != i) {
            throw ReflectorException("Reflector letters are not paired.");
        }
    }
}

/**
 * @brief Passes a signal through the reflector.
 *
 * @param index The zero-based input position.
 *
 * @return The zero-based output position paired with the input.
 *
 * @throws ReflectorException If the index is out of range.
 */
std::size_t Reflector::Reflect(std::size_t index) const {
    if (index >= wiring_.size()) {
        throw ReflectorException("Index out of bounds for reflector.");
    }

    return wiring_[index];
}

}   // namespace enigmasim
