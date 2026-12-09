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
#ifndef REFLECTOR_H_
#define REFLECTOR_H_
#include <string>
#include <vector>
#include "Alphabet.h"
#include "CommonDataTypes.h"

namespace enigmasim {

class ReflectorException : public EnigmaSimBaseException {
 public:
    using EnigmaSimBaseException::EnigmaSimBaseException;
};

class Reflector {
 public:
    Reflector(const Alphabet& alphabet, const std::u32string& wiring);

    std::size_t Reflect(std::size_t index) const;

 private:
    /// Output position for each input position.
    std::vector<std::size_t> wiring_;
};

}   // namespace enigmasim

#endif  // REFLECTOR_H_
