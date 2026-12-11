#include <doctest.h>
#include <cstddef>
#include <string>
#include <vector>
#include "AlphabetDefinitions.h"
#include "EnigmaMachine.h"
#include "ReflectorDefinitions.h"
#include "RotorDefinitions.h"

using enigmasim::Alphabet;
using enigmasim::EnigmaMachine;
using enigmasim::Plugboard;
using enigmasim::Reflector;
using enigmasim::Rotor;

namespace {

const Alphabet kLatin(enigmasim::ALPHABET_ENGLISH);

// Enigma I, rotors I-II-III (left to right), reflector B, no plugboard.
EnigmaMachine MakeMachine() {
    std::vector<Rotor> rotors;
    rotors.emplace_back(kLatin, enigmasim::ROTOR_I.wiring,
                        enigmasim::ROTOR_I.notches);
    rotors.emplace_back(kLatin, enigmasim::ROTOR_II.wiring,
                        enigmasim::ROTOR_II.notches);
    rotors.emplace_back(kLatin, enigmasim::ROTOR_III.wiring,
                        enigmasim::ROTOR_III.notches);

    return EnigmaMachine(std::move(rotors),
                         Reflector(kLatin, enigmasim::REFLECTOR_B.wiring),
                         Plugboard(kLatin));
}

std::u32string Run(EnigmaMachine* machine, const std::u32string& text) {
    std::u32string result;
    for (char32_t c : text) {
        result += kLatin.ToSymbol(machine->Encode(kLatin.ToIndex(c)));
    }
    return result;
}

// The positions of all rotors, left to right, as letters.
std::u32string Positions(const EnigmaMachine& machine) {
    std::u32string result;
    for (std::size_t rotor = 0; rotor < 3; ++rotor) {
        result += kLatin.ToSymbol(machine.GetRotorPosition(rotor));
    }
    return result;
}

void SetPositions(EnigmaMachine* machine, const std::u32string& letters) {
    for (std::size_t rotor = 0; rotor < letters.size(); ++rotor) {
        machine->SetRotorPosition(rotor, kLatin.ToIndex(letters[rotor]));
    }
}

// Enigma I, rotors II-IV-V, reflector B, rings 02 21 12 and the plugboard
// used for the Barbarossa message of 1941.
EnigmaMachine MakeBarbarossaMachine() {
    std::vector<Rotor> rotors;
    rotors.emplace_back(kLatin, enigmasim::ROTOR_II.wiring,
                        enigmasim::ROTOR_II.notches);
    rotors.emplace_back(kLatin, enigmasim::ROTOR_IV.wiring,
                        enigmasim::ROTOR_IV.notches);
    rotors.emplace_back(kLatin, enigmasim::ROTOR_V.wiring,
                        enigmasim::ROTOR_V.notches);

    Plugboard plugboard(kLatin);
    const std::u32string pairs[] = {U"AV", U"BS", U"CG", U"DL", U"FU",
                                    U"HZ", U"IN", U"KM", U"OW", U"RX"};
    for (const std::u32string& pair : pairs) {
        plugboard.Connect(kLatin.ToIndex(pair[0]), kLatin.ToIndex(pair[1]));
    }

    return EnigmaMachine(std::move(rotors),
                         Reflector(kLatin, enigmasim::REFLECTOR_B.wiring),
                         std::move(plugboard));
}

}  // namespace

TEST_CASE("Machine encodes the well known AAAAA example") {
    EnigmaMachine machine = MakeMachine();

    CHECK(Run(&machine, U"AAAAA") == U"BDZGO");
}

TEST_CASE("Machine decrypts by encrypting again from the same start") {
    const std::u32string plain = U"THEQUICKBROWNFOXJUMPSOVERTHELAZYDOG";

    EnigmaMachine first = MakeMachine();
    const std::u32string cipher = Run(&first, plain);

    EnigmaMachine second = MakeMachine();
    CHECK(Run(&second, cipher) == plain);
    CHECK(cipher != plain);
}

TEST_CASE("Machine needs at least three rotors") {
    std::vector<Rotor> rotors;
    rotors.emplace_back(kLatin, enigmasim::ROTOR_I.wiring,
                        enigmasim::ROTOR_I.notches);
    rotors.emplace_back(kLatin, enigmasim::ROTOR_II.wiring,
                        enigmasim::ROTOR_II.notches);

    CHECK_THROWS_AS(EnigmaMachine(std::move(rotors),
                                  Reflector(kLatin, enigmasim::REFLECTOR_B.wiring),
                                  Plugboard(kLatin)),
                    enigmasim::EnigmaMachineException);
}

TEST_CASE("Machine never encodes a letter as itself") {
    EnigmaMachine machine = MakeMachine();
    const std::u32string cipher = Run(&machine, std::u32string(500, U'A'));

    for (char32_t c : cipher) {
        CHECK(c != U'A');
    }
}

TEST_CASE("Machine sets and gets rotor positions, left to right") {
    EnigmaMachine machine = MakeMachine();
    SetPositions(&machine, U"XYZ");

    CHECK(machine.GetRotorPosition(0) == kLatin.ToIndex(U'X'));
    CHECK(machine.GetRotorPosition(1) == kLatin.ToIndex(U'Y'));
    CHECK(machine.GetRotorPosition(2) == kLatin.ToIndex(U'Z'));
}

TEST_CASE("Machine rejects a rotor that does not exist") {
    EnigmaMachine machine = MakeMachine();

    CHECK_THROWS_AS(machine.SetRotorPosition(3, 0),
                    enigmasim::EnigmaMachineException);
    CHECK_THROWS_AS(machine.GetRotorPosition(3),
                    enigmasim::EnigmaMachineException);
}

TEST_CASE("Machine rejects a position outside the alphabet") {
    EnigmaMachine machine = MakeMachine();

    CHECK_THROWS_AS(machine.SetRotorPosition(0, kLatin.Size()),
                    enigmasim::RotorException);
}

TEST_CASE("Machine steps the right rotor on every key") {
    EnigmaMachine machine = MakeMachine();
    SetPositions(&machine, U"AAA");

    Run(&machine, U"A");
    CHECK(Positions(machine) == U"AAB");
    Run(&machine, U"A");
    CHECK(Positions(machine) == U"AAC");
}

TEST_CASE("Machine double steps the middle rotor") {
    EnigmaMachine machine = MakeMachine();
    SetPositions(&machine, U"ADU");

    Run(&machine, U"A");
    CHECK(Positions(machine) == U"ADV");
    Run(&machine, U"A");
    CHECK(Positions(machine) == U"AEW");
    Run(&machine, U"A");
    CHECK(Positions(machine) == U"BFX");
    Run(&machine, U"A");
    CHECK(Positions(machine) == U"BFY");
}

TEST_CASE("Machine starting from set positions is reversible") {
    const std::u32string plain = U"ATTACKATDAWN";

    EnigmaMachine first = MakeMachine();
    SetPositions(&first, U"ADU");
    const std::u32string cipher = Run(&first, plain);

    EnigmaMachine second = MakeMachine();
    SetPositions(&second, U"ADU");
    CHECK(Run(&second, cipher) == plain);
}

TEST_CASE("Machine sets and gets ring settings, left to right") {
    EnigmaMachine machine = MakeMachine();
    machine.SetRingSetting(0, 1);
    machine.SetRingSetting(1, 20);
    machine.SetRingSetting(2, 11);

    CHECK(machine.GetRingSetting(0) == 1);
    CHECK(machine.GetRingSetting(1) == 20);
    CHECK(machine.GetRingSetting(2) == 11);
}

TEST_CASE("Machine rejects bad ring setting requests") {
    EnigmaMachine machine = MakeMachine();

    CHECK_THROWS_AS(machine.SetRingSetting(3, 0),
                    enigmasim::EnigmaMachineException);
    CHECK_THROWS_AS(machine.GetRingSetting(3),
                    enigmasim::EnigmaMachineException);
    CHECK_THROWS_AS(machine.SetRingSetting(0, kLatin.Size()),
                    enigmasim::RotorException);
}

TEST_CASE("Ring settings do not change where the rotors step") {
    EnigmaMachine machine = MakeMachine();
    machine.SetRingSetting(0, 5);
    machine.SetRingSetting(1, 9);
    machine.SetRingSetting(2, 13);
    SetPositions(&machine, U"ADU");

    Run(&machine, U"AAAA");
    CHECK(Positions(machine) == U"BFY");
}

TEST_CASE("Machine decrypts the Barbarossa message of 1941") {
    const std::u32string cipher =
        U"EDPUDNRGYSZRCXNUYTPOMRMBOFKTBZREZKMLXLVEFGUEYSIOZVEQMIKUBPMMYLKLTTDEI"
        U"SMDICAGYKUACTCDOMOHWXMUUIAUBSTSLRNBZSZWNRFXWFYSSXJZVIJHIDISHPRKLKAYUP"
        U"ADTXQSPINQMATLPIFSVKDASCTACDPBOPVHJK";
    const std::u32string plain =
        U"AUFKLXABTEILUNGXVONXKURTINOWAXKURTINOWAXNORDWESTLXSEBEZXSEBEZXUAFFLIE"
        U"GERSTRASZERIQTUNGXDUBROWKIXDUBROWKIXOPOTSCHKAXOPOTSCHKAXUMXEINSAQTDRE"
        U"INULLXUHRANGETRETENXANGRIFFXINFXRGTX";

    EnigmaMachine machine = MakeBarbarossaMachine();
    machine.SetRingSetting(0, 1);
    machine.SetRingSetting(1, 20);
    machine.SetRingSetting(2, 11);
    SetPositions(&machine, U"BLA");

    CHECK(Run(&machine, cipher) == plain);
}

TEST_CASE("Machine plugs added through GetPlugboard change the output") {
    EnigmaMachine plain = MakeMachine();
    const std::u32string unplugged = Run(&plain, U"HELLOWORLD");

    EnigmaMachine plugged = MakeMachine();
    plugged.GetPlugboard().Connect(kLatin.ToIndex(U'H'), kLatin.ToIndex(U'Q'));
    plugged.GetPlugboard().Connect(kLatin.ToIndex(U'L'), kLatin.ToIndex(U'Z'));

    CHECK(Run(&plugged, U"HELLOWORLD") != unplugged);
}

TEST_CASE("Machine output returns once the plugs are removed") {
    EnigmaMachine plain = MakeMachine();
    const std::u32string unplugged = Run(&plain, U"HELLOWORLD");

    EnigmaMachine machine = MakeMachine();
    machine.GetPlugboard().Connect(kLatin.ToIndex(U'H'), kLatin.ToIndex(U'Q'));
    machine.GetPlugboard().Disconnect(kLatin.ToIndex(U'Q'));

    CHECK(Run(&machine, U"HELLOWORLD") == unplugged);

    machine.GetPlugboard().Connect(kLatin.ToIndex(U'H'), kLatin.ToIndex(U'Q'));
    machine.GetPlugboard().Clear();
    SetPositions(&machine, U"AAA");
    CHECK(Run(&machine, U"HELLOWORLD") == unplugged);
}

TEST_CASE("Machine decrypts Barbarossa with plugs added after construction") {
    const std::u32string cipher =
        U"EDPUDNRGYSZRCXNUYTPOMRMBOFKTBZREZKMLXLVEFGUEYSIOZVEQMIKUBPMMYLKLTTDEI"
        U"SMDICAGYKUACTCDOMOHWXMUUIAUBSTSLRNBZSZWNRFXWFYSSXJZVIJHIDISHPRKLKAYUP"
        U"ADTXQSPINQMATLPIFSVKDASCTACDPBOPVHJK";
    const std::u32string plain =
        U"AUFKLXABTEILUNGXVONXKURTINOWAXKURTINOWAXNORDWESTLXSEBEZXSEBEZXUAFFLIE"
        U"GERSTRASZERIQTUNGXDUBROWKIXDUBROWKIXOPOTSCHKAXOPOTSCHKAXUMXEINSAQTDRE"
        U"INULLXUHRANGETRETENXANGRIFFXINFXRGTX";

    std::vector<Rotor> rotors;
    rotors.emplace_back(kLatin, enigmasim::ROTOR_II.wiring,
                        enigmasim::ROTOR_II.notches);
    rotors.emplace_back(kLatin, enigmasim::ROTOR_IV.wiring,
                        enigmasim::ROTOR_IV.notches);
    rotors.emplace_back(kLatin, enigmasim::ROTOR_V.wiring,
                        enigmasim::ROTOR_V.notches);
    EnigmaMachine machine(std::move(rotors),
                          Reflector(kLatin, enigmasim::REFLECTOR_B.wiring),
                          Plugboard(kLatin));

    const std::u32string pairs[] = {U"AV", U"BS", U"CG", U"DL", U"FU",
                                    U"HZ", U"IN", U"KM", U"OW", U"RX"};
    for (const std::u32string& pair : pairs) {
        machine.GetPlugboard().Connect(kLatin.ToIndex(pair[0]),
                                       kLatin.ToIndex(pair[1]));
    }
    machine.SetRingSetting(0, 1);
    machine.SetRingSetting(1, 20);
    machine.SetRingSetting(2, 11);
    SetPositions(&machine, U"BLA");

    CHECK(Run(&machine, cipher) == plain);
}

TEST_CASE("Machine plugboard can be read through a const machine") {
    EnigmaMachine machine = MakeMachine();
    machine.GetPlugboard().Connect(0, 1);

    const EnigmaMachine& view = machine;
    REQUIRE(view.GetPlugboard().GetConnections().size() == 1);
    CHECK(view.GetPlugboard().Process(0) == 1);
}
