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
#ifndef ALPHABET_H_
#define ALPHABET_H_
#include <cstddef>
#include <string>
#include "CommonDataTypes.h"

namespace enigmasim {

class AlphabetException : public EnigmaSimBaseException {
 public:
    using EnigmaSimBaseException::EnigmaSimBaseException;
};

class Alphabet {
 public:
    explicit Alphabet(std::u32string symbols);

    /**
     * @brief Gets the number of symbols in the alphabet.
     *
     * @return The alphabet size.
     */
    std::size_t Size() const {
        return symbols_.size();
    }

    bool Contains(char32_t symbol) const;
    std::size_t ToIndex(char32_t symbol) const;
    char32_t ToSymbol(std::size_t index) const;

 private:
    std::u32string symbols_;
};

}   // namespace enigmasim

#endif  // ALPHABET_H_
