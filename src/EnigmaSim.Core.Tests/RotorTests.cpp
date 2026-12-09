#include <doctest.h>
#include <cstddef>
#include <string>
#include "Rotor.h"

using enigmasim::Alphabet;
using enigmasim::Rotor;
using enigmasim::RotorException;

namespace {

const Alphabet kLatin(U"ABCDEFGHIJKLMNOPQRSTUVWXYZ");
const std::u32string kRotorI = U"EKMFLGDQVZNTOWYHXUSPAIBRCJ";

}  // namespace

TEST_CASE("Rotor follows its wiring going forward") {
    const Rotor rotor(kLatin, kRotorI);

    for (std::size_t i = 0; i < kLatin.Size(); ++i) {
        CHECK(rotor.EncodeForward(i) == kLatin.ToIndex(kRotorI[i]));
    }
}

TEST_CASE("Rotor wiring is not reciprocal") {
    const Rotor rotor(kLatin, kRotorI);
    const std::size_t a = kLatin.ToIndex(U'A');
    const std::size_t e = kLatin.ToIndex(U'E');

    CHECK(rotor.EncodeForward(a) == e);
    CHECK(rotor.EncodeBackward(e) == a);
    CHECK(rotor.EncodeForward(e) == kLatin.ToIndex(U'L'));
}

TEST_CASE("Rotor backward reverses forward for every position") {
    const Rotor rotor(kLatin, kRotorI);

    for (std::size_t i = 0; i < kLatin.Size(); ++i) {
        CHECK(rotor.EncodeBackward(rotor.EncodeForward(i)) == i);
        CHECK(rotor.EncodeForward(rotor.EncodeBackward(i)) == i);
    }
}

TEST_CASE("Rotor works with a non A-Z alphabet") {
    const Alphabet digits(U"0123456789");
    const Rotor rotor(digits, U"1234567890");

    CHECK(rotor.EncodeForward(9) == 0);
    CHECK(rotor.EncodeBackward(0) == 9);
}

TEST_CASE("Rotor rejects invalid wiring") {
    const Alphabet alphabet(U"ABC");

    CHECK_THROWS_AS(Rotor(alphabet, U"AB"), RotorException);
    CHECK_THROWS_AS(Rotor(alphabet, U"ABCA"), RotorException);
    CHECK_THROWS_AS(Rotor(alphabet, U"AAC"), RotorException);
    CHECK_THROWS_AS(Rotor(alphabet, U"ABZ"), RotorException);
}

TEST_CASE("Rotor names the unknown symbol in its error") {
    const Alphabet alphabet(U"ABC");

    CHECK_THROWS_WITH_AS(Rotor(alphabet, U"ABÅ"),
                         "Wiring contains symbol '\xC3\x85' not in alphabet",
                         RotorException);
}

TEST_CASE("Rotor rejects an out of range position") {
    const Rotor rotor(kLatin, kRotorI);

    CHECK_THROWS_AS(rotor.EncodeForward(26), RotorException);
    CHECK_THROWS_AS(rotor.EncodeBackward(26), RotorException);
}

TEST_CASE("Rotor starts at position zero and can be positioned") {
    Rotor rotor(kLatin, kRotorI);
    CHECK(rotor.GetPosition() == 0);

    rotor.SetPosition(25);
    CHECK(rotor.GetPosition() == 25);
}

TEST_CASE("Rotor rejects an out of range starting position") {
    Rotor rotor(kLatin, kRotorI);
    rotor.SetPosition(3);

    CHECK_THROWS_AS(rotor.SetPosition(26), RotorException);
    CHECK(rotor.GetPosition() == 3);
}

TEST_CASE("Rotor steps by one and wraps around") {
    Rotor rotor(kLatin, kRotorI);
    rotor.Step();
    CHECK(rotor.GetPosition() == 1);

    rotor.SetPosition(25);
    rotor.Step();
    CHECK(rotor.GetPosition() == 0);
}

TEST_CASE("Rotor position offsets the wiring") {
    Rotor rotor(kLatin, kRotorI);
    rotor.SetPosition(kLatin.ToIndex(U'B'));

    CHECK(rotor.EncodeForward(kLatin.ToIndex(U'A')) == kLatin.ToIndex(U'J'));
    CHECK(rotor.EncodeBackward(kLatin.ToIndex(U'J')) == kLatin.ToIndex(U'A'));
}

TEST_CASE("Rotor round trips at every position") {
    Rotor rotor(kLatin, kRotorI);

    for (std::size_t position = 0; position < kLatin.Size(); ++position) {
        rotor.SetPosition(position);
        for (std::size_t i = 0; i < kLatin.Size(); ++i) {
            CHECK(rotor.EncodeBackward(rotor.EncodeForward(i)) == i);
        }
    }
}

TEST_CASE("Rotor is at its notch only in the notch position") {
    Rotor rotor(kLatin, kRotorI, U"Q");

    for (std::size_t position = 0; position < kLatin.Size(); ++position) {
        rotor.SetPosition(position);
        CHECK(rotor.AtNotch() == (position == kLatin.ToIndex(U'Q')));
    }
}

TEST_CASE("Rotor supports more than one notch") {
    // Naval rotors VI, VII and VIII have notches at Z and M
    Rotor rotor(kLatin, U"JPGVOUMFYQBENHZRDKASXLICTW", U"ZM");

    for (std::size_t position = 0; position < kLatin.Size(); ++position) {
        rotor.SetPosition(position);
        const bool expected = position == kLatin.ToIndex(U'Z') ||
                              position == kLatin.ToIndex(U'M');
        CHECK(rotor.AtNotch() == expected);
    }
}

TEST_CASE("Rotor without notches is never at a notch") {
    Rotor rotor(kLatin, kRotorI);

    for (std::size_t position = 0; position < kLatin.Size(); ++position) {
        rotor.SetPosition(position);
        CHECK_FALSE(rotor.AtNotch());
    }
}

TEST_CASE("Rotor reaches its notch by stepping") {
    Rotor rotor(kLatin, kRotorI, U"Q");
    rotor.SetPosition(kLatin.ToIndex(U'P'));
    CHECK_FALSE(rotor.AtNotch());

    rotor.Step();
    CHECK(rotor.AtNotch());

    rotor.Step();
    CHECK_FALSE(rotor.AtNotch());
}

TEST_CASE("Rotor rejects an unknown notch symbol") {
    CHECK_THROWS_AS(Rotor(kLatin, kRotorI, U"1"), RotorException);
    CHECK_THROWS_AS(Rotor(kLatin, kRotorI, U"Qq"), RotorException);
}

TEST_CASE("Rotor ring setting defaults to zero and can be set") {
    Rotor rotor(kLatin, kRotorI);
    CHECK(rotor.GetRingSetting() == 0);

    rotor.SetRingSetting(25);
    CHECK(rotor.GetRingSetting() == 25);

    CHECK_THROWS_AS(rotor.SetRingSetting(26), RotorException);
    CHECK(rotor.GetRingSetting() == 25);
}

TEST_CASE("Rotor ring setting offsets the wiring") {
    Rotor rotor(kLatin, kRotorI);
    const std::size_t a = kLatin.ToIndex(U'A');
    const std::size_t k = kLatin.ToIndex(U'K');
    rotor.SetRingSetting(1);

    CHECK(rotor.EncodeForward(a) == k);
    CHECK(rotor.EncodeBackward(k) == a);
}

TEST_CASE("Rotor equal ring setting and position cancel out") {
    const Rotor plain(kLatin, kRotorI);
    Rotor offset(kLatin, kRotorI);

    for (std::size_t shift = 0; shift < kLatin.Size(); ++shift) {
        offset.SetPosition(shift);
        offset.SetRingSetting(shift);
        for (std::size_t i = 0; i < kLatin.Size(); ++i) {
            CHECK(offset.EncodeForward(i) == plain.EncodeForward(i));
            CHECK(offset.EncodeBackward(i) == plain.EncodeBackward(i));
        }
    }
}

TEST_CASE("Rotor round trips at every position and ring setting") {
    Rotor rotor(kLatin, kRotorI);

    for (std::size_t ring = 0; ring < kLatin.Size(); ++ring) {
        rotor.SetRingSetting(ring);
        for (std::size_t position = 0; position < kLatin.Size(); ++position) {
            rotor.SetPosition(position);
            for (std::size_t i = 0; i < kLatin.Size(); ++i) {
                REQUIRE(rotor.EncodeBackward(rotor.EncodeForward(i)) == i);
            }
        }
    }
}

TEST_CASE("Rotor ring setting does not move the notch") {
    Rotor rotor(kLatin, kRotorI, U"Q");
    rotor.SetRingSetting(5);
    rotor.SetPosition(kLatin.ToIndex(U'Q'));

    CHECK(rotor.AtNotch());
}
