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
#include "Utf8.h"

namespace enigmasim {

/**
 * @brief Converts a single Unicode symbol to UTF-8.
 *
 * The symbol is not validated; it is expected to be a Unicode code point.
 *
 * @param symbol The code point to convert.
 *
 * @return The symbol encoded as one to four bytes.
 */
std::string ToUtf8(char32_t symbol) {
    std::string out;
    if (symbol < 0x80) {            // 1 byte: plain ASCII
        out += static_cast<char>(symbol);
    } else if (symbol < 0x800) {    // 2 bytes: includes Å, Ä, Ö
        out += static_cast<char>(0xC0 | (symbol >> 6));
        out += static_cast<char>(0x80 | (symbol & 0x3F));
    } else if (symbol < 0x10000) {  // 3 bytes
        out += static_cast<char>(0xE0 | (symbol >> 12));
        out += static_cast<char>(0x80 | ((symbol >> 6) & 0x3F));
        out += static_cast<char>(0x80 | (symbol & 0x3F));
    } else {                        // 4 bytes
        out += static_cast<char>(0xF0 | (symbol >> 18));
        out += static_cast<char>(0x80 | ((symbol >> 12) & 0x3F));
        out += static_cast<char>(0x80 | ((symbol >> 6) & 0x3F));
        out += static_cast<char>(0x80 | (symbol & 0x3F));
    }

    return out;
}

/**
 * @brief Converts a string of Unicode symbols to UTF-8.
 *
 * Each symbol is converted as by the single-symbol overload.
 *
 * @param text The code points to convert.
 *
 * @return The text encoded as UTF-8.
 */
std::string ToUtf8(const std::u32string& text) {
    std::string result;
    for (char32_t symbol : text) {
        result += ToUtf8(symbol);
    }

    return result;
}

}   // namespace enigmasim
