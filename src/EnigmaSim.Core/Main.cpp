/*
This source file is part of EnigmaMachineSimulator
For the latest info, see https://github.com/SwatKat1977/EnigmaMachineSimulator

Copyright 2025 SwatKat1977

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
#include <iostream>
#include <string>
#include "EnigmaMachine.h"
#include "AlphabetDefinitions.h"
#include "MachineBuilder.h"
#include "MachineDefinitions.h"
#include "Utf8.h"
#include "Version.h"

void PrintCipherBlock(const std::string prefix,
                      const std::string& cipherBlock) {
    std::cout << prefix << "\n";
    std::size_t blockCount = 0;
    for (char character : cipherBlock) {
        if (character == ' ') {
            continue;
        }

        std::cout << character;

        if (++blockCount % 5 == 0) {
            std::cout << ' ';

            if (blockCount % 40 == 0) {
                std::cout << '\n';
            }
        }
    }
    std::cout << '\n';
}

void TestBDZGO() {
    enigmasim::MachineSettings settings{
        { "I", "II", "III" },   // Rotors I-II-III
        "B",                    // Reflector B
        { 0, 0, 0 },            // Rings 01 01 01
        { 0, 0, 0 },            // Positions AAA
        U""                     // No plugs
    };
    auto machine = enigmasim::BuildMachine(enigmasim::ENIGMA_I, settings);

    std::string testInput = "AAAAA";

    std::string out;
    for (char32_t c : testInput) {
        const std::size_t in = enigmasim::ALPHABET_ENGLISH.ToIndex(c);
        out += enigmasim::ToUtf8(enigmasim::ALPHABET_ENGLISH.ToSymbol(
            machine.Encode(in)));
    }

    std::cout << "Input  [AAAAA] : " << testInput << "\n";
    std::cout << "Output [BDZGO] : " << out << "\n";
}

void TestBarbarossaMessage() {
    std::cout << "Barbarossa Message Test" << std::endl;

    enigmasim::MachineSettings settings{
        { "II", "IV", "V"},  // Rotors [left to right] : II, IV, V
        "B",                 // Reflector B
        { 1, 20, 11 },       // Ring Settings: 02 21 12 (indices 1, 20, 11)
        { 1, 11, 0 },        // Rotor positions: BLA (indices 1, 11, 0)
        U"AV BS CG DL FU HZ IN KM OW RX"    // Plugboard wiring
    };

    auto machine = BuildMachine(enigmasim::ENIGMA_I, settings);

    std::string cipherText =
        "EDPUD NRGYS ZRCXN UYTPO MRMBO FKTBZ REZKM LXLVE FGUEY SIOZV EQMIK "
        "UBPMM YLKLT TDEIS MDICA GYKUA CTCDO MOHWX MUUIA UBSTS LRNBZ SZWNR "
        "FXWFY SSXJZ VIJHI DISHP RKLKA YUPAD TXQSP INQMA TLPIF SVKDA SCTAC "
        "DPBOP VHJK";

    PrintCipherBlock("Cipher text:", cipherText);

    std::string plainText =
        "AUFKL XABTE ILUNG XVONX KURTI NOWAX KURTI NOWAX NORDW ESTLX SEBEZ "
        "XSEBE ZXUAF FLIEG ERSTR ASZER IQTUN GXDUB ROWKI XDUBR OWKIX OPOTS "
        "CHKAX OPOTS CHKAX UMXEI NSAQT DREIN ULLXU HRANG ETRET ENXAN GRIFF "
        "XINFX RGTX";

    std::string out;
    for (char32_t c : cipherText) {
        // Ignore any spaces.
        if (c == ' ') continue;

        const std::size_t in = enigmasim::ALPHABET_ENGLISH.ToIndex(c);
        out += enigmasim::ToUtf8(enigmasim::ALPHABET_ENGLISH.ToSymbol(
               machine.Encode(in)));
    }

    std::cout << "\n";

    PrintCipherBlock("Plain Text:", out);

    std::string expected;
    for (char c : plainText) {
        if (c != ' ') expected += c;
    }
    std::cout << (out == expected ? "PASS" : "FAIL") << "\n";
}

int main() {
    std::cout << "EnigmaMachineSimulator V" << enigmasim::VERSION_STRING 
              << "\n";
    TestBDZGO();
    TestBarbarossaMessage();
}
