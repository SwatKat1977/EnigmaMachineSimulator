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
#include <algorithm>
#include "Alphabet.h"
#include "CommonDataTypes.h"
#include "Rotor.h"
#include "Utf8.h"

namespace enigmasim {

/**
 * @brief Constructs a rotor from its wiring.
 *
 * The symbol at each place in the wiring is the output for the alphabet
 * symbol at the same place. The rotor starts at position zero.
 *
 * @param alphabet The alphabet used by the machine.
 * @param wiring Every alphabet symbol exactly once, in wired order.
 * @param notches The symbols at which the rotor is at a notch. May be empty.
 *
 * @throws RotorException If the wiring is the wrong length, contains an
 *         unknown symbol or uses a symbol more than once, or if a notch
 *         is an unknown symbol.
 */
Rotor::Rotor(const Alphabet& alphabet,
             const std::u32string& wiring,
             const std::u32string& notches) {
    const std::size_t size = alphabet.Size();
    if (wiring.size() != size) {
        throw RotorException("Wiring and alphabet must be same length");
    }

    for (char32_t notch : notches) {
        if (!alphabet.Contains(notch)) {
            throw RotorException("Notch contains symbol '" +
                ToUtf8(notch) +
                "' not in alphabet");
        }
        notches_.push_back(alphabet.ToIndex(notch));
    }

    forward_.resize(size);

    // 'size' marks an entry that hasn't been filled yet - not a valid index.
    backward_.assign(size, size);

    for (std::size_t from = 0; from < size; ++from) {
        if (!alphabet.Contains(wiring[from])) {
            throw RotorException("Wiring contains symbol '" +
                ToUtf8(wiring[from]) +
                "' not in alphabet");
        }

        // Check for duplicate symbols in wiring, using 'size' as a sentinel
        // value.
        const std::size_t to = alphabet.ToIndex(wiring[from]);
        if (backward_[to] != size) {
            throw RotorException("Wiring uses a symbol more than once");
        }

        forward_[from] = to;
        backward_[to]  = from;
    }
}

/**
 * @brief Passes a signal through the rotor towards the reflector.
 *
 * The current rotor position is taken into account.
 *
 * @param index The contact position where the signal enters.
 *
 * @return The contact position where the signal leaves.
 *
 * @throws RotorException If the position is out of range.
 */
std::size_t Rotor::EncodeForward(std::size_t index) const {
    if (index >= forward_.size()) {
        throw RotorException("Index not on rotor");
    }

    const std::size_t size = forward_.size();
    const std::size_t shifted = (index + position_ + size - ringSetting_)
        % size;
    return (forward_[shifted] + size - position_ + ringSetting_) % size;
}

/**
 * @brief Passes a signal through the rotor away from the reflector.
 *
 * This reverses EncodeForward at the same rotor position.
 *
 * @param index The contact position where the signal enters.
 *
 * @return The contact position where the signal leaves.
 *
 * @throws RotorException If the position is out of range.
 */
std::size_t Rotor::EncodeBackward(std::size_t index) const {
    if (index >= backward_.size()) {
        throw RotorException("Index not on rotor");
    }

    const std::size_t size = backward_.size();
    const std::size_t shifted = (index + position_ + size - ringSetting_)
        % size;
    return (backward_[shifted] + size - position_ + ringSetting_) % size;
}

/**
 * @brief Turns the rotor to a given position.
 *
 * @param position The new zero-based rotor position.
 *
 * @throws RotorException If the position is out of range.
 */
void Rotor::SetPosition(std::size_t position) {
    if (position >= forward_.size()) {
        throw RotorException("Position not on rotor");
    }
    position_ = position;
}

/**
 * @brief Gets the current rotor position.
 *
 * @return The zero-based rotor position.
 */
std::size_t Rotor::GetPosition() const {
    return position_;
}

/**
 * @brief Advances the rotor by one position.
 *
 * The last position wraps around to zero.
 */
void Rotor::Step() {
    position_ = (position_ + 1) % forward_.size();
}

/**
 * @brief Checks whether the rotor is at one of its notch positions.
 *
 * The machine uses this, before stepping, to decide whether the next rotor
 * should also move.
 *
 * @return true if the current position is a notch; otherwise, false.
 */
bool Rotor::AtNotch() const {
    return std::find(notches_.begin(), notches_.end(), position_) !=
        notches_.end();
}

/**
 * @brief Sets the ring setting (Ringstellung) of the rotor.
 *
 * The ring setting offsets the internal wiring from the rotor position. It
 * does not change where the notches are.
 *
 * @param ringSetting The zero-based ring setting; key sheet 01 is zero.
 *
 * @throws RotorException If the ring setting is out of range.
 */
void Rotor::SetRingSetting(std::size_t ringSetting) {
    if (ringSetting >= forward_.size()) {
        throw RotorException("Ring setting not on rotor");
    }

    ringSetting_ = ringSetting;
}

/**
 * @brief Gets the current ring setting.
 *
 * @return The zero-based ring setting.
 */
std::size_t Rotor::GetRingSetting() const {
    return ringSetting_;
}

}   // namespace enigmasim
