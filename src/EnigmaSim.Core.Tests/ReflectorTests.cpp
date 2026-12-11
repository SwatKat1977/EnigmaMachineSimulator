#include <doctest.h>
#include <cstddef>
#include <string>
#include "Reflector.h"
#include "ReflectorDefinitions.h"

using enigmasim::Alphabet;
using enigmasim::Reflector;
using enigmasim::ReflectorException;

namespace {

const Alphabet kLatin(U"ABCDEFGHIJKLMNOPQRSTUVWXYZ");
const std::u32string kReflectorB = U"YRUHQSLDPXNGOKMIEBFZCWVJAT";

}  // namespace

TEST_CASE("Reflector follows its wiring") {
    const Reflector reflector(kLatin, kReflectorB);

    for (std::size_t i = 0; i < kLatin.Size(); ++i) {
        CHECK(reflector.Reflect(i) == kLatin.ToIndex(kReflectorB[i]));
    }
}

TEST_CASE("Reflector is reciprocal and never returns its input") {
    const Reflector reflector(kLatin, kReflectorB);

    for (std::size_t i = 0; i < kLatin.Size(); ++i) {
        CHECK(reflector.Reflect(i) != i);
        CHECK(reflector.Reflect(reflector.Reflect(i)) == i);
    }
}

TEST_CASE("Reflector works with a non A-Z alphabet") {
    const Alphabet digits(U"0123456789");
    const Reflector reflector(digits, U"1032547698");

    CHECK(reflector.Reflect(0) == 1);
    CHECK(reflector.Reflect(9) == 8);
}

TEST_CASE("Reflector rejects wiring of the wrong length") {
    const Alphabet alphabet(U"ABCD");

    CHECK_THROWS_AS(Reflector(alphabet, U"BA"), ReflectorException);
    CHECK_THROWS_AS(Reflector(alphabet, U"BADCA"), ReflectorException);
}

TEST_CASE("Reflector rejects unknown and duplicate symbols") {
    const Alphabet alphabet(U"ABCD");

    CHECK_THROWS_AS(Reflector(alphabet, U"BADZ"), ReflectorException);
    CHECK_THROWS_AS(Reflector(alphabet, U"BADA"), ReflectorException);
}

TEST_CASE("Reflector rejects a symbol wired to itself") {
    const Alphabet alphabet(U"ABCD");

    CHECK_THROWS_AS(Reflector(alphabet, U"ABDC"), ReflectorException);
    CHECK_THROWS_AS(Reflector(alphabet, U"BACD"), ReflectorException);
}

TEST_CASE("Reflector rejects wiring that is not in pairs") {
    const Alphabet alphabet(U"ABCD");

    CHECK_THROWS_AS(Reflector(alphabet, U"BCDA"), ReflectorException);
}

TEST_CASE("Reflector rejects an index outside the alphabet") {
    const Reflector reflector(kLatin, kReflectorB);

    CHECK_THROWS_AS(reflector.Reflect(kLatin.Size()), ReflectorException);
}

TEST_CASE("Reflector accepts every defined reflector") {
    CHECK_NOTHROW(Reflector(kLatin, enigmasim::REFLECTOR_A.wiring));
    CHECK_NOTHROW(Reflector(kLatin, enigmasim::REFLECTOR_B.wiring));
    CHECK_NOTHROW(Reflector(kLatin, enigmasim::REFLECTOR_C.wiring));
    CHECK_NOTHROW(Reflector(kLatin, enigmasim::REFLECTOR_B_THIN.wiring));
    CHECK_NOTHROW(Reflector(kLatin, enigmasim::REFLECTOR_C_THIN.wiring));
}
