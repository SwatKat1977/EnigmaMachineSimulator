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
inline const RotorDefinition ROTOR_I    { "I",
                                   U"EKMFLGDQVZNTOWYHXUSPAIBRCJ", U"Q"
};
inline const RotorDefinition ROTOR_II   { "II",
                                   U"AJDKSIRUXBLHWTMCQGZNPYFVOE", U"E"
};
inline const RotorDefinition ROTOR_III  { "III",
                                   U"BDFHJLCPRTXVZNYEIWGAKMUSQO", U"V"
};
inline const RotorDefinition ROTOR_IV   { "IV",
                                   U"ESOVPZJAYQUIRHXLNFTGKDCMWB", U"J"
};
inline const RotorDefinition ROTOR_V    { "V",
                                   U"VZBRGITYUPSDNHLXAWMJQOFECK", U"Z"
};
inline const RotorDefinition ROTOR_VI   { "VI",
                                   U"JPGVOUMFYQBENHZRDKASXLICTW", U"ZM"
};
inline const RotorDefinition ROTOR_VII  { "VII",
                                   U"NZJHGRCXMYSWBOUFAIVLPEKQDT", U"ZM"
};
inline const RotorDefinition ROTOR_VIII { "VIII",
                                   U"FKQHTLXOCBJSPDZRAMEWNIUYGV", U"ZM"
};

// Rotor Family: M4
inline const RotorDefinition ROTOR_BETA  { "Beta",
                                   U"LEYJVCNIXWPBQMDRTAKZGFUHOS", U""
};
inline const RotorDefinition ROTOR_GAMMA { "Gamma",
                                   U"FSOKANUERHMBTIYCWLQPZXVGJD", U""
};

}   // namespace enigmasim

#endif  // ROTORDEFINITIONS_H_
