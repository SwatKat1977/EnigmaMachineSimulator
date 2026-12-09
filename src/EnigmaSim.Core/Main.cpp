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
#include <vector>
#include "EnigmaMachine.h"
#include "Rotor.h"
#include "AlphabetDefinitions.h"
#include "Plugboard.h"
#include "Reflector.h"
#include "ReflectorDefinitions.h"
#include "RotorDefinitions.h"
#include "Utf8.h"

void PrintCipherBlock(std::string prefix, std::string& cipherBlock) {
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
    // Define test rotors
    std::vector<enigmasim::Rotor> rotors;
    rotors.push_back(enigmasim::Rotor(enigmasim::ALPHABET_ENGLISH,
                                      enigmasim::ROTOR_I.wiring,
                                      enigmasim::ROTOR_I.notches));
    rotors.push_back(enigmasim::Rotor(enigmasim::ALPHABET_ENGLISH,
                                      enigmasim::ROTOR_II.wiring,
                                      enigmasim::ROTOR_II.notches));
    rotors.push_back(enigmasim::Rotor(enigmasim::ALPHABET_ENGLISH,
                                      enigmasim::ROTOR_III.wiring,
                                      enigmasim::ROTOR_III.notches));

    enigmasim::Reflector reflector(enigmasim::ALPHABET_ENGLISH,
                                   enigmasim::REFLECTOR_B);

    enigmasim::Plugboard plugboard(enigmasim::ALPHABET_ENGLISH, 0);

    enigmasim::EnigmaMachine machine(rotors, reflector, plugboard);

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
    std::cout << "Barbaross Message Test" << std::endl;

    // Rotors [left to right] : II, IV, V
    std::vector<enigmasim::Rotor> rotors;
    rotors.push_back(enigmasim::Rotor(enigmasim::ALPHABET_ENGLISH,
        enigmasim::ROTOR_II.wiring,
        enigmasim::ROTOR_II.notches));
    rotors.push_back(enigmasim::Rotor(enigmasim::ALPHABET_ENGLISH,
        enigmasim::ROTOR_IV.wiring,
        enigmasim::ROTOR_IV.notches));
    rotors.push_back(enigmasim::Rotor(enigmasim::ALPHABET_ENGLISH,
        enigmasim::ROTOR_V.wiring,
        enigmasim::ROTOR_V.notches));

    // Start positions: BLA (indices 1, 11, 0)
    rotors[0].SetPosition(1);
    rotors[1].SetPosition(11);
    rotors[2].SetPosition(0);

    // Ring Settings: 02 21 12 (indices 1, 20, 11)
    rotors[0].SetRingSetting(1);
    rotors[1].SetRingSetting(20);
    rotors[2].SetRingSetting(11);

    enigmasim::Reflector reflector(enigmasim::ALPHABET_ENGLISH,
        enigmasim::REFLECTOR_B);

    enigmasim::Plugboard plugboard(enigmasim::ALPHABET_ENGLISH, 10);

    enigmasim::EnigmaMachine machine(rotors, reflector, plugboard);

    // Plugboard: AV BS CG DL FU HZ IN KM OW RX
    enigmasim::ConnectPairs(&machine.GetPlugboard(),
        enigmasim::ALPHABET_ENGLISH,
        U"AV BS CG DL FU HZ IN KM OW RX");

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
}

int main() {
    TestBDZGO();
    TestBarbarossaMessage();
}
