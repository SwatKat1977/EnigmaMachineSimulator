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
#include <utility>
#include <vector>
#include "EnigmaMachine.h"

namespace enigmasim {

/**
 * @brief Constructs a machine from its parts.
 *
 * @param rotors The rotors, ordered left to right as on a key sheet. The
 *        rightmost three take part in stepping.
 * @param reflector The reflector.
 * @param plugboard The plugboard.
 *
 * @throws EnigmaMachineException If there are fewer than three rotors.
 */
EnigmaMachine::EnigmaMachine(std::vector<Rotor> rotors,
                             Reflector reflector,
                             Plugboard plugboard)
    : rotors_(std::move(rotors)),
      reflector_(std::move(reflector)),
      plugboard_(std::move(plugboard)) {
    if (rotors_.size() < 3) {
        throw EnigmaMachineException("Machine needs at least three rotors");
    }
}

/**
 * @brief Encodes one symbol, stepping the rotors first.
 *
 * @param index The zero-based input position.
 *
 * @return The zero-based output position.
 *
 * @throws PlugboardException, RotorException or ReflectorException If the
 *         index is out of range.
 */
std::size_t EnigmaMachine::Encode(std::size_t index) {
    StepRotors();

    index = plugboard_.Process(index);

    for (auto it = rotors_.rbegin(); it != rotors_.rend(); ++it) {
        index = it->EncodeForward(index);
    }

    index = reflector_.Reflect(index);
    for (auto it = rotors_.begin(); it != rotors_.end(); ++it) {
        index = it->EncodeBackward(index);
    }

    index = plugboard_.Process(index);

    return index;
}

/**
 * @brief Steps the rotors, including the middle rotor double step.
 *
 * Both notches are read before any rotor moves. The middle rotor steps once
 * even when it is carried by the right rotor and is at its own notch.
 */
void EnigmaMachine::StepRotors() {
    const std::size_t right = rotors_.size() - 1;
    const std::size_t middle = right - 1;
    const std::size_t left = right - 2;

    // Read both notches before any rotor moves.
    const bool rightAtNotch = rotors_[right].AtNotch();
    const bool middleAtNotch = rotors_[middle].AtNotch();

    if (middleAtNotch) {
        rotors_[left].Step();
    }

    // One step only, even if both are true.
    if (rightAtNotch || middleAtNotch) {
        rotors_[middle].Step();
    }

    rotors_[right].Step();
}

/**
 * @brief Sets the current position of one rotor.
 *
 * @param rotor Which rotor to set, counted from the left. Zero is the
 *        leftmost rotor, as on a key sheet.
 * @param index The zero-based alphabet position to turn the rotor to.
 *
 * @throws EnigmaMachineException If there is no rotor at that place.
 * @throws RotorException If the alphabet position is out of range.
 */
void EnigmaMachine::SetRotorPosition(std::size_t rotor, std::size_t index) {
    if (rotor >= rotors_.size()) {
        throw EnigmaMachineException("Invalid rotor position");
    }

    rotors_[rotor].SetPosition(index);
}

/**
 * @brief Gets the current position of one rotor.
 *
 * @param rotor Which rotor to read, counted from the left. Zero is the
 *        leftmost rotor, as on a key sheet.
 *
 * @return The zero-based alphabet position of the rotor.
 *
 * @throws EnigmaMachineException If there is no rotor at that place.
 */
std::size_t EnigmaMachine::GetRotorPosition(std::size_t rotor) const {
    if (rotor >= rotors_.size()) {
        throw EnigmaMachineException("Invalid rotor position");
    }

    return rotors_[rotor].GetPosition();
}

/**
 * @brief Sets the ring setting for one rotor.
 *
 * @param rotor Which rotor to set, counted from the left. Zero is the
 *        leftmost rotor, as on a key sheet.
 * @param index The zero-based alphabet position to set rotor ring position to.
 *
 * @throws EnigmaMachineException If there is no rotor at that place.
 * @throws RotorException If the alphabet position is out of range.
 */
void EnigmaMachine::SetRingSetting(std::size_t rotor, std::size_t ringSetting) {
    if (rotor >= rotors_.size()) {
        throw EnigmaMachineException("Invalid rotor position");
    }

    rotors_[rotor].SetRingSetting(ringSetting);
}

/**
 * @brief Gets the current ring setting of one rotor.
 *
 * @param position Which rotor to read, counted from the left. Zero is the
 *        leftmost rotor, as on a key sheet.
 *
 * @return The zero-based alphabet position of the rotor's ring setting.
 *
 * @throws EnigmaMachineException If there is no rotor at that place.
 */
std::size_t EnigmaMachine::GetRingSetting(std::size_t rotor) const {
    if (rotor >= rotors_.size()) {
        throw EnigmaMachineException("Invalid rotor position");
    }

    return rotors_[rotor].GetRingSetting();
}

/**
 * @brief Gets the machine's plugboard so that wires can be changed.
 *
 * Wires added or removed through the returned plugboard take effect on the
 * next call to Encode.
 *
 * @return A reference to the plugboard, valid for the life of the machine.
 */
Plugboard& EnigmaMachine::GetPlugboard() {
    return plugboard_;
}

/**
 * @brief Gets the machine's plugboard for reading only.
 *
 * @return A constant reference to the plugboard, valid for the life of the
 *         machine.
 */
const Plugboard& EnigmaMachine::GetPlugboard() const {
    return plugboard_;
}

}   // namespace enigmasim
