#include <doctest.h>
#include <string>
#include "MachineBuilder.h"
#include "MachineDefinitions.h"

using enigmasim::BuildMachine;
using enigmasim::EnigmaMachine;
using enigmasim::MachineBuilderException;
using enigmasim::MachineSettings;

namespace {

// Rotors I-II-III, reflector B, rings 01 01 01, start AAA, no plugs.
MachineSettings BasicSettings() {
    return { {"I", "II", "III"}, "B", {0, 0, 0}, {0, 0, 0}, U"" };
}

std::u32string Run(EnigmaMachine* machine, const std::u32string& text) {
    const enigmasim::Alphabet& alphabet = enigmasim::ALPHABET_ENGLISH;
    std::u32string result;
    for (char32_t c : text) {
        result += alphabet.ToSymbol(machine->Encode(alphabet.ToIndex(c)));
    }
    return result;
}

}  // namespace

TEST_CASE("Builder makes a working Enigma I") {
    EnigmaMachine machine = BuildMachine(enigmasim::ENIGMA_I, BasicSettings());

    CHECK(Run(&machine, U"AAAAA") == U"BDZGO");
}

TEST_CASE("Builder applies rotors, rings, positions and plugs") {
    // The opening of the Barbarossa message of 1941. Start position BLA.
    EnigmaMachine machine = BuildMachine(
        enigmasim::ENIGMA_I,
        { {"II", "IV", "V"}, "B", {1, 20, 11}, {1, 11, 0},
          U"AV BS CG DL FU HZ IN KM OW RX" });

    CHECK(Run(&machine, U"EDPUDNRGYSZRCXNUYTPO") == U"AUFKLXABTEILUNGXVONX");
}

TEST_CASE("Builder allows the naval rotors on an M3") {
    MachineSettings settings = BasicSettings();
    settings.rotors = {"VI", "VII", "VIII"};

    EnigmaMachine first = BuildMachine(enigmasim::ENIGMA_M3, settings);
    const std::u32string cipher = Run(&first, U"ATTACKATDAWN");

    EnigmaMachine second = BuildMachine(enigmasim::ENIGMA_M3, settings);
    CHECK(Run(&second, cipher) == U"ATTACKATDAWN");
}

TEST_CASE("Builder rejects a rotor the machine does not have") {
    MachineSettings settings = BasicSettings();
    settings.rotors = {"I", "II", "VI"};

    CHECK_THROWS_AS(BuildMachine(enigmasim::ENIGMA_I, settings),
                    MachineBuilderException);
}

TEST_CASE("Builder rejects the same rotor used twice") {
    MachineSettings settings = BasicSettings();
    settings.rotors = {"I", "II", "I"};

    CHECK_THROWS_AS(BuildMachine(enigmasim::ENIGMA_I, settings),
                    MachineBuilderException);
}

TEST_CASE("Builder rejects a reflector the machine does not have") {
    MachineSettings settings = BasicSettings();
    settings.reflector = "A";

    CHECK_THROWS_AS(BuildMachine(enigmasim::ENIGMA_M3, settings),
                    MachineBuilderException);
}

TEST_CASE("Builder rejects the wrong number of rotors") {
    MachineSettings settings = BasicSettings();
    settings.rotors = {"I", "II"};

    CHECK_THROWS_AS(BuildMachine(enigmasim::ENIGMA_I, settings),
                    MachineBuilderException);
}

TEST_CASE("Builder rejects the wrong number of ring settings") {
    MachineSettings settings = BasicSettings();
    settings.ringSettings = {0, 0};

    CHECK_THROWS_AS(BuildMachine(enigmasim::ENIGMA_I, settings),
                    MachineBuilderException);
}

TEST_CASE("Builder rejects the wrong number of positions") {
    MachineSettings settings = BasicSettings();
    settings.positions = {0, 0, 0, 0};

    CHECK_THROWS_AS(BuildMachine(enigmasim::ENIGMA_I, settings),
                    MachineBuilderException);
}

TEST_CASE("Builder rejects a ring setting outside the alphabet") {
    MachineSettings settings = BasicSettings();
    settings.ringSettings = {0, 26, 0};

    CHECK_THROWS_AS(BuildMachine(enigmasim::ENIGMA_I, settings),
                    enigmasim::RotorException);
}

TEST_CASE("Builder rejects bad plug pairs") {
    MachineSettings settings = BasicSettings();
    settings.plugPairs = U"AB AC";

    CHECK_THROWS_AS(BuildMachine(enigmasim::ENIGMA_I, settings),
                    enigmasim::PlugboardException);
}
