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
#ifndef MACHINEDEFINITIONS_H_
#define MACHINEDEFINITIONS_H_
#include <vector>
#include "AlphabetDefinitions.h"
#include "MachineDefinition.h"
#include "ReflectorDefinitions.h"
#include "RotorDefinitions.h"

namespace enigmasim {

inline const std::vector<const RotorDefinition*> ROTORS_ENIGMA_I = {
    &ROTOR_I, &ROTOR_II, &ROTOR_III, &ROTOR_IV, &ROTOR_V
};

inline const std::vector<const RotorDefinition*> ROTORS_M3 = {
    &ROTOR_I, &ROTOR_II, &ROTOR_III, &ROTOR_IV, &ROTOR_V,
    &ROTOR_VI, &ROTOR_VII, &ROTOR_VIII
};

inline const MachineDefinition ENIGMA_I{
    "Enigma I",
    &ALPHABET_ENGLISH,
    { ROTORS_ENIGMA_I, ROTORS_ENIGMA_I, ROTORS_ENIGMA_I },
    { &REFLECTOR_A, &REFLECTOR_B, &REFLECTOR_C },
    10
};

inline const MachineDefinition ENIGMA_M3{
    "Enigma M3",
    &ALPHABET_ENGLISH,
    { ROTORS_M3, ROTORS_M3, ROTORS_M3 },
    { &REFLECTOR_B, &REFLECTOR_C },
    10
};

}   // namespace enigmasim

#endif  // MACHINEDEFINITIONS_H_
