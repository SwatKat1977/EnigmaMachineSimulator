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
#ifndef REFLECTORDEFINITIONS_H_
#define REFLECTORDEFINITIONS_H_
#include "ReflectorDefinition.h"

namespace enigmasim {

// Reflector Family: Enigma I, M3

inline const ReflectorDefinition REFLECTOR_A{ "A",
    U"EJMZALYXVBWFCRQUONTSPIKHGD"
};
inline const ReflectorDefinition REFLECTOR_B{ "B",
    U"YRUHQSLDPXNGOKMIEBFZCWVJAT"
};
inline const ReflectorDefinition REFLECTOR_C{ "C",
    U"FVPJIAOYEDRZXWGCTKUQSBNMHL"
};

// Thin reflectors: M4 only, used with Beta or Gamma
inline const ReflectorDefinition REFLECTOR_B_THIN{ "B Thin",
    U"ENKQAUYWJICOPBLMDXZVFTHRGS"
};
inline const ReflectorDefinition REFLECTOR_C_THIN{ "C Thin",
    U"RDOBJNTKVEHMLFCWZAXGYIPSUQ"
};

}   // namespace enigmasim

#endif  // REFLECTORDEFINITIONS_H_
