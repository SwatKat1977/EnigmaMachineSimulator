#include <doctest.h>
#include <string>
#include "Utf8.h"

using enigmasim::ToUtf8;

TEST_CASE("ToUtf8 encodes each UTF-8 length") {
    CHECK(ToUtf8(U'A') == "A");
    CHECK(ToUtf8(U'Å') == "\xC3\x85");
    CHECK(ToUtf8(U'€') == "\xE2\x82\xAC");
    CHECK(ToUtf8(U'\U0001F600') == "\xF0\x9F\x98\x80");
}

TEST_CASE("ToUtf8 converts a whole string") {
    CHECK(ToUtf8(std::u32string(U"")) == "");
    CHECK(ToUtf8(std::u32string(U"AB")) == "AB");
    CHECK(ToUtf8(std::u32string(U"ÅÄÖ")) ==
          "\xC3\x85\xC3\x84\xC3\x96");
}
