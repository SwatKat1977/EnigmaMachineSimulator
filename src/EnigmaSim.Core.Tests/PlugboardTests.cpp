#include <doctest.h>
#include <cstddef>
#include <utility>
#include "Plugboard.h"

using enigmasim::Alphabet;
using enigmasim::ConnectPairs;
using enigmasim::Plugboard;
using enigmasim::PlugboardException;

namespace {

const Alphabet kLatin(U"ABCDEFGHIJKLMNOPQRSTUVWXYZ");

}  // namespace

TEST_CASE("Plugboard passes unconnected positions straight through") {
    const Plugboard plugboard(kLatin);

    for (std::size_t i = 0; i < kLatin.Size(); ++i) {
        CHECK(plugboard.Process(i) == i);
    }
    CHECK(plugboard.GetConnections().empty());
}

TEST_CASE("Plugboard swaps connected positions in both directions") {
    Plugboard plugboard(kLatin);
    plugboard.Connect(0, 21);

    CHECK(plugboard.Process(0) == 21);
    CHECK(plugboard.Process(21) == 0);
    CHECK(plugboard.Process(1) == 1);
}

TEST_CASE("Plugboard lists connections in the order they were made") {
    Plugboard plugboard(kLatin);
    plugboard.Connect(5, 2);
    plugboard.Connect(0, 1);

    const auto& connections = plugboard.GetConnections();
    REQUIRE(connections.size() == 2);
    CHECK(connections[0].first == 5);
    CHECK(connections[0].second == 2);
    CHECK(connections[1].first == 0);
    CHECK(connections[1].second == 1);
}

TEST_CASE("Plugboard rejects invalid connections") {
    Plugboard plugboard(kLatin);
    plugboard.Connect(0, 1);

    CHECK_THROWS_AS(plugboard.Connect(2, 2), PlugboardException);
    CHECK_THROWS_AS(plugboard.Connect(0, 2), PlugboardException);
    CHECK_THROWS_AS(plugboard.Connect(2, 1), PlugboardException);
    CHECK_THROWS_AS(plugboard.Connect(26, 2), PlugboardException);
    CHECK_THROWS_AS(plugboard.Connect(2, 26), PlugboardException);
    CHECK(plugboard.GetConnections().size() == 1);
}

TEST_CASE("Plugboard rejects an out of range position") {
    const Plugboard plugboard(kLatin);

    CHECK_THROWS_AS(plugboard.Process(26), PlugboardException);
}

TEST_CASE("Plugboard enforces the maximum number of pairs") {
    Plugboard plugboard(kLatin, 2);
    plugboard.Connect(0, 1);
    plugboard.Connect(2, 3);

    CHECK_THROWS_AS(plugboard.Connect(4, 5), PlugboardException);
    CHECK(plugboard.Process(4) == 4);
}

TEST_CASE("Plugboard limits maxPairs to half the alphabet") {
    CHECK_NOTHROW(Plugboard(kLatin, 13));
    CHECK_THROWS_AS(Plugboard(kLatin, 14), PlugboardException);
    CHECK_THROWS_AS(Plugboard(kLatin, static_cast<std::size_t>(-1)),
                    PlugboardException);
}

TEST_CASE("Plugboard disconnect frees both ends of the wire") {
    Plugboard plugboard(kLatin);
    plugboard.Connect(0, 1);
    plugboard.Disconnect(0);

    CHECK(plugboard.Process(0) == 0);
    CHECK(plugboard.Process(1) == 1);
    CHECK(plugboard.GetConnections().empty());
}

TEST_CASE("Plugboard disconnect works from either end") {
    Plugboard plugboard(kLatin);
    plugboard.Connect(0, 1);
    plugboard.Disconnect(1);

    CHECK(plugboard.Process(0) == 0);
    CHECK(plugboard.Process(1) == 1);
    CHECK(plugboard.GetConnections().empty());
}

TEST_CASE("Plugboard disconnect leaves other wires alone") {
    Plugboard plugboard(kLatin);
    plugboard.Connect(0, 1);
    plugboard.Connect(2, 3);
    plugboard.Connect(4, 5);
    plugboard.Disconnect(3);

    CHECK(plugboard.Process(2) == 2);
    CHECK(plugboard.Process(0) == 1);
    CHECK(plugboard.Process(5) == 4);
    REQUIRE(plugboard.GetConnections().size() == 2);
    CHECK(plugboard.GetConnections()[0] == std::make_pair<std::size_t,
                                                          std::size_t>(0, 1));
    CHECK(plugboard.GetConnections()[1] == std::make_pair<std::size_t,
                                                          std::size_t>(4, 5));
}

TEST_CASE("Plugboard disconnect rejects bad positions") {
    Plugboard plugboard(kLatin);
    plugboard.Connect(0, 1);

    CHECK_THROWS_AS(plugboard.Disconnect(2), PlugboardException);
    CHECK_THROWS_AS(plugboard.Disconnect(kLatin.Size()), PlugboardException);
}

TEST_CASE("Plugboard letters can be connected again after disconnecting") {
    Plugboard plugboard(kLatin);
    plugboard.Connect(0, 1);
    plugboard.Disconnect(0);
    plugboard.Connect(0, 2);

    CHECK(plugboard.Process(0) == 2);
    CHECK(plugboard.Process(1) == 1);
}

TEST_CASE("Plugboard disconnect frees a place under the maximum") {
    Plugboard plugboard(kLatin, 2);
    plugboard.Connect(0, 1);
    plugboard.Connect(2, 3);
    CHECK_THROWS_AS(plugboard.Connect(4, 5), PlugboardException);

    plugboard.Disconnect(0);
    CHECK_NOTHROW(plugboard.Connect(4, 5));
}

TEST_CASE("Plugboard clear removes every wire") {
    Plugboard plugboard(kLatin, 3);
    plugboard.Connect(0, 1);
    plugboard.Connect(2, 3);
    plugboard.Connect(4, 5);
    plugboard.Clear();

    for (std::size_t i = 0; i < kLatin.Size(); ++i) {
        CHECK(plugboard.Process(i) == i);
    }
    CHECK(plugboard.GetConnections().empty());

    // The maximum is unchanged, so three new wires still fit and a fourth
    // does not.
    plugboard.Connect(6, 7);
    plugboard.Connect(8, 9);
    plugboard.Connect(10, 11);
    CHECK_THROWS_AS(plugboard.Connect(12, 13), PlugboardException);
}

TEST_CASE("ConnectPairs connects every pair in the text") {
    Plugboard plugboard(kLatin);
    ConnectPairs(&plugboard, kLatin, U"AV BS CG DL FU HZ IN KM OW RX");

    CHECK(plugboard.GetConnections().size() == 10);
    CHECK(plugboard.Process(kLatin.ToIndex(U'A')) == kLatin.ToIndex(U'V'));
    CHECK(plugboard.Process(kLatin.ToIndex(U'X')) == kLatin.ToIndex(U'R'));
    CHECK(plugboard.Process(kLatin.ToIndex(U'E')) == kLatin.ToIndex(U'E'));
}

TEST_CASE("ConnectPairs ignores extra spaces and accepts empty text") {
    Plugboard plugboard(kLatin);

    ConnectPairs(&plugboard, kLatin, U"");
    CHECK(plugboard.GetConnections().empty());

    ConnectPairs(&plugboard, kLatin, U"   ");
    CHECK(plugboard.GetConnections().empty());

    ConnectPairs(&plugboard, kLatin, U"  AB   CD  ");
    CHECK(plugboard.GetConnections().size() == 2);
}

TEST_CASE("ConnectPairs adds to wires that are already there") {
    Plugboard plugboard(kLatin);
    plugboard.Connect(kLatin.ToIndex(U'A'), kLatin.ToIndex(U'B'));
    ConnectPairs(&plugboard, kLatin, U"CD EF");

    CHECK(plugboard.GetConnections().size() == 3);
}

TEST_CASE("ConnectPairs rejects a group that is not two letters") {
    Plugboard plugboard(kLatin);

    CHECK_THROWS_AS(ConnectPairs(&plugboard, kLatin, U"A"),
                    PlugboardException);
    CHECK_THROWS_AS(ConnectPairs(&plugboard, kLatin, U"AB CDE"),
                    PlugboardException);
}

TEST_CASE("ConnectPairs rejects a symbol that is not in the alphabet") {
    Plugboard plugboard(kLatin);

    CHECK_THROWS_AS(ConnectPairs(&plugboard, kLatin, U"A1"),
                    PlugboardException);
    CHECK_THROWS_AS(ConnectPairs(&plugboard, kLatin, U"ab"),
                    PlugboardException);
}

TEST_CASE("ConnectPairs passes on Connect errors") {
    Plugboard plugboard(kLatin, 2);

    CHECK_THROWS_AS(ConnectPairs(&plugboard, kLatin, U"AA"),
                    PlugboardException);
    CHECK_THROWS_AS(ConnectPairs(&plugboard, kLatin, U"AB AC"),
                    PlugboardException);
    CHECK_THROWS_AS(ConnectPairs(&plugboard, kLatin, U"AB CD EF"),
                    PlugboardException);
}

TEST_CASE("ConnectPairs is all or nothing") {
    Plugboard plugboard(kLatin);
    plugboard.Connect(kLatin.ToIndex(U'A'), kLatin.ToIndex(U'B'));

    CHECK_THROWS_AS(ConnectPairs(&plugboard, kLatin, U"CD EF G1"),
                    PlugboardException);
    CHECK_THROWS_AS(ConnectPairs(&plugboard, kLatin, U"CD EF AG"),
                    PlugboardException);

    // Only the wire that was there before is left.
    REQUIRE(plugboard.GetConnections().size() == 1);
    CHECK(plugboard.Process(kLatin.ToIndex(U'C')) == kLatin.ToIndex(U'C'));
    CHECK(plugboard.Process(kLatin.ToIndex(U'E')) == kLatin.ToIndex(U'E'));
}

TEST_CASE("ConnectPairs works with a non A-Z alphabet") {
    const Alphabet digits(U"0123456789");
    Plugboard plugboard(digits, 5);
    ConnectPairs(&plugboard, digits, U"01 23");

    CHECK(plugboard.Process(0) == 1);
    CHECK(plugboard.Process(3) == 2);
}
