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
#ifndef ROTORDEFINITIONS_H_
#define ROTORDEFINITIONS_H_
#include "RotorDefinition.h"

namespace enigmasim {

// Rotor Family: Enigma I, M3, M4
const RotorDefinition ROTOR_I    { U"EKMFLGDQVZNTOWYHXUSPAIBRCJ", U"Q" };
const RotorDefinition ROTOR_II   { U"AJDKSIRUXBLHWTMCQGZNPYFVOE", U"E" };
const RotorDefinition ROTOR_III  { U"BDFHJLCPRTXVZNYEIWGAKMUSQO", U"V" };
const RotorDefinition ROTOR_IV   { U"ESOVPZJAYQUIRHXLNFTGKDCMWB", U"J" };
const RotorDefinition ROTOR_V    { U"VZBRGITYUPSDNHLXAWMJQOFECK", U"Z" };
const RotorDefinition ROTOR_VI   { U"JPGVOUMFYQBENHZRDKASXLICTW", U"ZM" };
const RotorDefinition ROTOR_VII  { U"NZJHGRCXMYSWBOUFAIVLPEKQDT", U"ZM" };
const RotorDefinition ROTOR_VIII { U"FKQHTLXOCBJSPDZRAMEWNIUYGV", U"ZM" };

// Rotor Family: M4
const RotorDefinition ROTOR_BETA  { U"LEYJVCNIXWPBQMDRTAKZGFUHOS", U"" };
const RotorDefinition ROTOR_GAMMA { U"FSOKANUERHMBTIYCWLQPZXVGJD", U"" };

}   // namespace enigmasim

#endif  // ROTORDEFINITIONS_H_
