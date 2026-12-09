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
#ifndef PLUGBOARD_H_
#define PLUGBOARD_H_
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>
#include "Alphabet.h"
#include "CommonDataTypes.h"

namespace enigmasim {

using PlugboardConnections = std::vector<std::pair<std::size_t, std::size_t>>;

class PlugboardException : public EnigmaSimBaseException {
 public:
    using EnigmaSimBaseException::EnigmaSimBaseException;
};

class Plugboard {
 public:
    explicit Plugboard(const Alphabet& alphabet,
                       std::size_t maxPairs = 10);

    void Connect(std::size_t src, std::size_t dest);

    std::size_t Process(std::size_t index) const;

    const PlugboardConnections& GetConnections() const;

    void Disconnect(std::size_t position);

    void Clear();

 private:
    bool IsValidIndex(std::size_t index) const;

    std::size_t maxPairs_;
    std::vector<std::size_t> mapping_;
    PlugboardConnections connections_;
};

void ConnectPairs(Plugboard* plugboard, const Alphabet& alphabet,
                  const std::u32string& pairs);

}   // namespace enigmasim

#endif  // PLUGBOARD_H_
