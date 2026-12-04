#include <NVTools/String/Hash.hpp>

#include <gtest/gtest.h>

#include <cstdint>
#include <string>
#include <string_view>

namespace Str = NVTools::String;
using NVTools::String::Literals::operator""_hash;

namespace {

    // The reference values of FNV-1a 64, from its specification.
    constexpr std::uint64_t kEmptyHash = 0xcbf29ce484222325;
    constexpr std::uint64_t kAHash = 0xaf63dc4c8601ec8c;
    constexpr std::uint64_t kFoobarHash = 0x85944171f73967e8;

}

// ── Compile time: hash() is constexpr and _hash is consteval ────────────────────────────────────

static_assert(Str::hash("") == kEmptyHash);
static_assert(Str::hash("a") == kAHash);
static_assert(Str::hash("foobar") == kFoobarHash);
static_assert("foobar"_hash == Str::hash("foobar"));

// ── Run time ────────────────────────────────────────────────────────────────────────────────────

TEST(HashTests, MatchesTheReferenceValues)
{
    const std::string empty;
    const std::string a = "a";
    const std::string foobar = "foobar";
    EXPECT_EQ(Str::hash(empty), kEmptyHash);
    EXPECT_EQ(Str::hash(a), kAHash);
    EXPECT_EQ(Str::hash(foobar), kFoobarHash);
}

TEST(HashTests, RunTimeMatchesCompileTime)
{
    const std::string command = "start";
    EXPECT_EQ(Str::hash(command), "start"_hash);
}

TEST(HashTests, DifferentStringsGiveDifferentHashes)
{
    EXPECT_NE(Str::hash("start"), Str::hash("stop"));
    EXPECT_NE(Str::hash("ab"), Str::hash("ba"));
    EXPECT_NE(Str::hash("a"), Str::hash("A"));
    EXPECT_NE(Str::hash(""), Str::hash(std::string_view("\0", 1)));
}

TEST(HashTests, HashesEveryByte)
{
    const std::string_view withNull("a\0b", 3);
    EXPECT_NE(Str::hash(withNull), Str::hash("ab"));
    EXPECT_NE(Str::hash("café"), Str::hash("cafe"));
    EXPECT_NE(Str::hash("\xFF"), Str::hash("\x7F"));   // a negative char counts as a byte
}

TEST(HashTests, SwitchesOnStrings)
{
    const auto action = [](std::string_view command) {
        switch (Str::hash(command)) {
            case "start"_hash: return 1;
            case "stop"_hash: return 2;
            default: return 0;
        }
    };
    EXPECT_EQ(action("start"), 1);
    EXPECT_EQ(action("stop"), 2);
    EXPECT_EQ(action("pause"), 0);
}
