#include <doctest.h>
#include "Alphabet.h"

using enigmasim::Alphabet;
using enigmasim::AlphabetException;

TEST_CASE("Alphabet reports its size") {
    CHECK(Alphabet(U"ABC").Size() == 3);
    CHECK(Alphabet(U"0123456789").Size() == 10);
}

TEST_CASE("Alphabet converts between symbols and positions") {
    const Alphabet alphabet(U"ABC");

    CHECK(alphabet.ToIndex(U'A') == 0);
    CHECK(alphabet.ToIndex(U'C') == 2);
    CHECK((alphabet.ToSymbol(0) == U'A'));
    CHECK((alphabet.ToSymbol(2) == U'C'));
}

TEST_CASE("Alphabet knows which symbols it contains") {
    const Alphabet alphabet(U"ABC");

    CHECK(alphabet.Contains(U'B'));
    CHECK_FALSE(alphabet.Contains(U'D'));
    CHECK_FALSE(alphabet.Contains(U'a'));
}

TEST_CASE("Alphabet supports non-ASCII symbols") {
    // Swedish A-133. Escapes keep this independent of the file encoding.
    const Alphabet alphabet(U"ABCDEFGHIJKLMNOPQRSTUVXYZÅÄÖ");

    CHECK(alphabet.Size() == 28);
    CHECK(alphabet.ToIndex(U'Å') == 25);
    CHECK((alphabet.ToSymbol(27) == U'Ö'));
}

TEST_CASE("Alphabet rejects invalid input") {
    CHECK_THROWS_AS(Alphabet(U"ABA"), AlphabetException);

    const Alphabet alphabet(U"ABC");
    CHECK_THROWS_AS(alphabet.ToIndex(U'Z'), AlphabetException);
    CHECK_THROWS_AS(alphabet.ToSymbol(3), AlphabetException);
}
