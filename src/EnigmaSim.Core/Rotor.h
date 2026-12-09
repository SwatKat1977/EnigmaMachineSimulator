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
#ifndef ROTOR_H_
#define ROTOR_H_
#include <string>
#include <vector>
#include "Alphabet.h"
#include "CommonDataTypes.h"

namespace enigmasim {

class RotorException : public EnigmaSimBaseException {
 public:
    using EnigmaSimBaseException::EnigmaSimBaseException;
};

class Rotor {
 public:
    Rotor(const Alphabet& alphabet,
          const std::u32string& wiring,
          const std::u32string& notches = U"");

    std::size_t EncodeForward(std::size_t index) const;
    std::size_t EncodeBackward(std::size_t index) const;

    void SetPosition(std::size_t position);

    std::size_t GetPosition() const;

    void Step();

    bool AtNotch() const;

    void SetRingSetting(std::size_t ringSetting);

    std::size_t GetRingSetting() const;

 private:
    /// Forward wiring transformation.
    std::vector<std::size_t> forward_;

    /// Backward wiring transformation.
    std::vector<std::size_t> backward_;

    /// Indices of notch trigger positions.
    std::vector<std::size_t> notches_;

    /// Current rotor position (index-based).
    std::size_t position_ = 0;

    /// Ring setting offset (index-based).
    std::size_t ringSetting_ = 0;
};

}   // namespace enigmasim

#endif  // ROTOR_H_
