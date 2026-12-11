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
#include <emscripten/bind.h>
#include <string>
#include "AlphabetDefinitions.h"
#include "MachineBuilder.h"
#include "MachineDefinitions.h"

namespace {

/**
 * @brief Encrypts text on an Enigma I with a fixed setup.
 *
 * The setup is rotors I-II-III, reflector B, rings 01 01 01, start position
 * AAA and no plugs. Lower case letters are accepted, and anything that is not
 * a letter is left out.
 *
 * @param text The text to encrypt.
 *
 * @return The encrypted letters.
 */
std::string Encrypt(const std::string& text) {
    const enigmasim::MachineSettings settings{
        { "I", "II", "III" },   // Rotors, left to right
        "B",                    // Reflector
        { 0, 0, 0 },            // Ring settings
        { 0, 0, 0 },            // Start positions
        U""                     // Plug pairs
    };
    auto machine = enigmasim::BuildMachine(enigmasim::ENIGMA_I, settings);
    const enigmasim::Alphabet& alphabet = enigmasim::ALPHABET_ENGLISH;

    std::string result;
    for (char character : text) {
        if (character >= 'a' && character <= 'z') {
            character = static_cast<char>(character - 'a' + 'A');
        }

        const char32_t symbol = static_cast<unsigned char>(character);
        if (!alphabet.Contains(symbol)) {
            continue;
        }

        const auto output = machine.Encode(alphabet.ToIndex(symbol));
        result += static_cast<char>(alphabet.ToSymbol(output));
    }

    return result;
}

}   // namespace

EMSCRIPTEN_BINDINGS(enigmasim) {
    emscripten::function("encrypt", &Encrypt);
}
