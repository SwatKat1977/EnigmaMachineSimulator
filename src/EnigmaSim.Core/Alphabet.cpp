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
#include <cstddef>
#include <utility>
#include "Alphabet.h"

namespace enigmasim {

/**
 * @brief Constructs an alphabet from an ordered set of symbols.
 *
 * The order of the symbols defines their positions, starting at zero.
 *
 * @param symbols The symbols used by the machine, each appearing once.
 *
 * @throws AlphabetException If a symbol appears more than once.
 */
Alphabet::Alphabet(std::u32string symbols) : symbols_(std::move(symbols)) {
    for (std::size_t i = 0; i < symbols_.size(); ++i) {
        if (symbols_.find(symbols_[i]) != i) {
            throw AlphabetException("Duplicate symbol in alphabet");
        }
    }
}

/**
 * @brief Checks whether a symbol belongs to the alphabet.
 *
 * The check is case sensitive.
 *
 * @param symbol The symbol to look for.
 *
 * @return true if the symbol is in the alphabet; otherwise, false.
 */
bool Alphabet::Contains(char32_t symbol) const {
    return symbols_.find(symbol) != std::u32string::npos;
}

/**
 * @brief Converts a symbol to its position in the alphabet.
 *
 * The lookup is case sensitive.
 *
 * @param symbol The symbol to convert.
 *
 * @return The zero-based position of the symbol.
 *
 * @throws AlphabetException If the symbol is not in the alphabet.
 */
std::size_t Alphabet::ToIndex(char32_t symbol) const {
    auto index = symbols_.find(symbol);
    if (index == std::u32string::npos) {
        throw AlphabetException("Symbol not found in alphabet");
    }
    return index;
}

/**
 * @brief Converts a position back to its symbol.
 *
 * @param index The zero-based position in the alphabet.
 *
 * @return The symbol at that position.
 *
 * @throws AlphabetException If the position is out of range.
 */
char32_t Alphabet::ToSymbol(std::size_t index) const {
    if (index >= symbols_.size()) {
        throw AlphabetException("Index out of bounds");
    }
    return symbols_[index];
}

}   // namespace enigmasim
