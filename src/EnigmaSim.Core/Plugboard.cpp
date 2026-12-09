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
#include <cstddef>
#include <numeric>
#include <string>
#include <utility>
#include <vector>
#include "Plugboard.h"
#include "Utf8.h"

namespace enigmasim {

/**
 * @brief Constructs a plugboard with one socket per alphabet symbol.
 *
 * Every position is initially wired to itself. Only the size of the
 * alphabet is used; no reference to it is kept.
 *
 * @param alphabet The alphabet used by the machine.
 * @param maxPairs The maximum number of pairs that can be connected.
 *
 * @throws PlugboardException If maxPairs is more than half the size of
 *         the alphabet.
 */
Plugboard::Plugboard(const Alphabet& alphabet, std::size_t maxPairs)
    : maxPairs_(maxPairs), mapping_(alphabet.Size()) {
    if (maxPairs_ > mapping_.size() / 2) {
        throw PlugboardException("Too many plugboard pairs for alphabet");
    }

    // Each position starts wired to itself
    std::iota(mapping_.begin(), mapping_.end(), std::size_t{ 0 });
}

/**
 * @brief Connects two positions on the plugboard.
 *
 * Establishes a bidirectional connection between two alphabet positions.
 * Each position can only take part in one connection.
 *
 * @param src The position of the first letter.
 * @param dest The position of the second letter.
 *
 * @throws PlugboardException If either position is out of range, both
 *         positions are the same, either position is already connected,
 *         or the maximum number of connections has been reached.
 */
void Plugboard::Connect(std::size_t src, std::size_t dest) {
    if (!IsValidIndex(src) || !IsValidIndex(dest)) {
        throw PlugboardException("Index not on plugboard");
    }

    if (src == dest) {
        throw PlugboardException(
            "Plugboard cannot connect a letter to itself");
    }

    // Check if already connected
    if (mapping_[src] != src || mapping_[dest] != dest) {
        throw PlugboardException("One of the letters is already connected");
    }


    if (connections_.size() >= static_cast<size_t>(maxPairs_)) {
        throw PlugboardException("Maximum plugboard connections reached");
    }

    // Make the connection
    mapping_[src] = dest;
    mapping_[dest] = src;
    connections_.push_back({src, dest});
}

/**
 * @brief Passes a signal through the plugboard.
 *
 * Returns the position connected to the supplied position. A position
 * with no connection is returned unchanged.
 *
 * @param index The alphabet position entering the plugboard.
 *
 * @return The alphabet position leaving the plugboard.
 *
 * @throws PlugboardException If the position is out of range.
 */
std::size_t Plugboard::Process(std::size_t index) const {
    if (!IsValidIndex(index)) {
        throw PlugboardException("Index not on plugboard");
    }
    return mapping_[index];
}

/**
 * @brief Retrieves the current plugboard connections.
 *
 * @return The connected position pairs, in the order they were made.
 */
const PlugboardConnections& Plugboard::GetConnections() const {
        return connections_;
}

/**
 * @brief Checks whether a position exists on the plugboard.
 *
 * @param index The alphabet position to check.
 *
 * @return true if the position is in range; otherwise, false.
 */
bool Plugboard::IsValidIndex(std::size_t index) const {
    return index < mapping_.size();
}

/**
 * @brief Removes the wire attached to a position.
 *
 * Frees both ends of the wire, so either position can be connected again,
 * and removes the pair from the list of connections.
 *
 * @param position The position at either end of the wire.
 *
 * @throws PlugboardException If the position is out of range or has no wire
 *         connected.
 */
void Plugboard::Disconnect(std::size_t position) {
    if (!IsValidIndex(position)) {
        throw PlugboardException("Invalid plugboard position");
    }

    if (mapping_[position] == position) {
        throw PlugboardException(
            "Plugboard wire is not connected");
    }

    // Clear mapping.
    std::size_t mappingDest = mapping_[position];
    mapping_[position] = position;
    mapping_[mappingDest] = mappingDest;

    std::erase_if(connections_,
        [position](const auto& pair) {
            return pair.first == position ||
                pair.second == position;
        });
}

/**
 * @brief Removes every wire from the plugboard.
 *
 * Every position is wired to itself again. The maximum number of pairs does
 * not change.
 */
void Plugboard::Clear() {
    // Reset each position to being wired to itself.
    std::iota(mapping_.begin(), mapping_.end(), std::size_t{ 0 });

    connections_.clear();
}

/**
 * @brief Connects several pairs of symbols from text such as "AV BS CG".
 *
 * Pairs are separated by spaces and extra spaces are ignored. The change is
 * all or nothing: if any pair is rejected, the plugboard is left exactly as
 * it was.
 *
 * @param plugboard The plugboard to add the wires to.
 * @param alphabet The alphabet used to turn symbols into positions.
 * @param pairs The pairs to connect, for example U"AV BS CG".
 *
 * @throws PlugboardException If a group is not exactly two symbols, a symbol
 *         is not in the alphabet, or Plugboard::Connect rejects a pair.
 */
void ConnectPairs(Plugboard* plugboard, const Alphabet& alphabet,
                  const std::u32string& pairs) {
    // Work on a copy so that a failure leaves the plugboard untouched.
    Plugboard working = *plugboard;

    std::size_t start = 0;
    while (start < pairs.size()) {
        if (pairs[start] == U' ') {
            ++start;
            continue;
        }

        std::size_t end = pairs.find(U' ', start);
        if (end == std::u32string::npos) {
            end = pairs.size();
        }

        const std::u32string group = pairs.substr(start, end - start);
        start = end;

        if (group.size() != 2) {
            throw PlugboardException("Plug pair '" + ToUtf8(group) +
                                     "' must have two letters");
        }

        for (char32_t symbol : group) {
            if (!alphabet.Contains(symbol)) {
                throw PlugboardException("Plug pair '" + ToUtf8(group) +
                                         "' contains a letter not in the "
                                         "alphabet: " +
                                         ToUtf8(symbol));
            }
        }

        working.Connect(alphabet.ToIndex(group[0]), alphabet.ToIndex(group[1]));
    }

    *plugboard = std::move(working);
}

}   // namespace enigmasim
