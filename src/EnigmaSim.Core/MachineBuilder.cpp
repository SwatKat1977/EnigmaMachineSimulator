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
#include <string>
#include <utility>
#include <vector>
#include "MachineBuilder.h"

namespace enigmasim {

namespace {

/**
 * @brief Finds a rotor by name among those allowed in a slot.
 *
 * @param allowed The rotors that can go in the slot.
 * @param name The name of the rotor wanted, for example "III".
 *
 * @return The matching rotor definition.
 *
 * @throws MachineBuilderException If no allowed rotor has that name.
 */
const RotorDefinition& FindRotor(
    const std::vector<const RotorDefinition*>& allowed,
    const std::string& name) {
    for (const RotorDefinition* rotor : allowed) {
        if (rotor->name == name) {
            return *rotor;
        }
    }

    throw MachineBuilderException("Rotor " + name +
        " cannot be used in that slot");
}

/**
 * @brief Finds a reflector by name among those a machine accepts.
 *
 * @param definition The model of machine.
 * @param name The name of the reflector wanted, for example "B".
 *
 * @return The matching reflector definition.
 *
 * @throws MachineBuilderException If the machine has no reflector of that
 *         name.
 */
const ReflectorDefinition& FindReflector(const MachineDefinition& definition,
                                         const std::string& name) {
    for (const ReflectorDefinition* reflector : definition.reflectors) {
        if (reflector->name == name) {
            return *reflector;
        }
    }

    throw MachineBuilderException(definition.name + " has no reflector " +
        name);
}

}   // namespace

/**
 * @brief Builds a machine of a given model from the user's settings.
 *
 * @param definition The model of machine to build.
 * @param settings The rotors, reflector, ring settings, start positions and
 *        plug pairs chosen.
 *
 * @return A machine ready to encode.
 *
 * @throws MachineBuilderException If the number of settings is wrong, a
 *         rotor or reflector is not allowed, or a rotor is used twice.
 * @throws RotorException If a ring setting or position is out of range.
 * @throws PlugboardException If the plug pairs are not valid.
 */
EnigmaMachine BuildMachine(const MachineDefinition& definition,
    const MachineSettings& settings) {
    const std::size_t count = definition.slots.size();
    if (settings.rotors.size() != count ||
        settings.ringSettings.size() != count ||
        settings.positions.size() != count) {
        throw MachineBuilderException(
            definition.name + " needs " + std::to_string(count) +
            " rotors, ring settings and positions");
    }

    const Alphabet& alphabet = *definition.alphabet;
    std::vector<Rotor> rotors;

    for (std::size_t slot = 0; slot < count; ++slot) {
        const std::string& name = settings.rotors[slot];

        // There was only one of each rotor in the box.
        for (std::size_t earlier = 0; earlier < slot; ++earlier) {
            if (settings.rotors[earlier] == name) {
                throw MachineBuilderException("Rotor " + name +
                    " is used twice");
            }
        }

        const RotorDefinition& chosen = FindRotor(definition.slots[slot], name);
        Rotor rotor(alphabet, chosen.wiring, chosen.notches);
        rotor.SetRingSetting(settings.ringSettings[slot]);
        rotor.SetPosition(settings.positions[slot]);
        rotors.push_back(std::move(rotor));
    }

    Reflector reflector(alphabet,
        FindReflector(definition, settings.reflector).wiring);

    Plugboard plugboard(alphabet, definition.maxPlugPairs);
    ConnectPairs(&plugboard, alphabet, settings.plugPairs);

    return EnigmaMachine(std::move(rotors), std::move(reflector),
        std::move(plugboard));
}

}   // namespace enigmasim
