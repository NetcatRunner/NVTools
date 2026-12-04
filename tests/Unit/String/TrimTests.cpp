#include <NVTools/String/Trim.hpp>

#include <gtest/gtest.h>

#include <string>
#include <string_view>

namespace Str = NVTools::String;

// ── Compile time: the views are constexpr ───────────────────────────────────────────────────────

static_assert(Str::trimView("  a b  ") == "a b");
static_assert(Str::ltrimView("  a  ") == "a  ");
static_assert(Str::rtrimView("  a  ") == "  a");

// ── Views ───────────────────────────────────────────────────────────────────────────────────────

TEST(TrimTests, TrimsWhitespaceAtBothEnds)
{
    EXPECT_EQ(Str::trimView(" \t\n hello \r\f\v "), "hello");
    EXPECT_EQ(Str::ltrimView("  hello  "), "hello  ");
    EXPECT_EQ(Str::rtrimView("  hello  "), "  hello");
}

TEST(TrimTests, KeepsTheCharactersInside)
{
    EXPECT_EQ(Str::trimView("  hello   world  "), "hello   world");
}

TEST(TrimTests, EmptyAndWhitespaceOnlyGiveEmpty)
{
    for (const std::string_view input : {"", "   ", " \t\n\r\f\v "}) {
        EXPECT_EQ(Str::trimView(input), "");
        EXPECT_EQ(Str::ltrimView(input), "");
        EXPECT_EQ(Str::rtrimView(input), "");
    }
}

TEST(TrimTests, NothingToTrimKeepsTheString)
{
    EXPECT_EQ(Str::trimView("abc"), "abc");
    EXPECT_EQ(Str::trimView("  abc  ", ""), "  abc  ");
}

TEST(TrimTests, TrimsCustomCharacters)
{
    EXPECT_EQ(Str::trimView("--==title==--", "-="), "title");
    EXPECT_EQ(Str::ltrimView("0042", "0"), "42");
    EXPECT_EQ(Str::rtrimView("3.1400", "0"), "3.14");
}

TEST(TrimTests, ViewPointsIntoTheSource)
{
    const std::string source = "  abc  ";
    EXPECT_EQ(Str::trimView(source).data(), std::string_view(source).substr(2).data());
}

// ── In place ────────────────────────────────────────────────────────────────────────────────────

TEST(TrimTests, TrimsInPlace)
{
    std::string both = "  a b  ";
    std::string left = "  a b  ";
    std::string right = "  a b  ";
    Str::trim(both);
    Str::ltrim(left);
    Str::rtrim(right);
    EXPECT_EQ(both, "a b");
    EXPECT_EQ(left, "a b  ");
    EXPECT_EQ(right, "  a b");
}

TEST(TrimTests, InPlaceEmptiesAWhitespaceOnlyString)
{
    for (const std::string& input : {std::string(), std::string("  \t ")}) {
        std::string both = input;
        std::string left = input;
        std::string right = input;
        Str::trim(both);
        Str::ltrim(left);
        Str::rtrim(right);
        EXPECT_TRUE(both.empty());
        EXPECT_TRUE(left.empty());
        EXPECT_TRUE(right.empty());
    }
}

TEST(TrimTests, InPlaceTrimsCustomCharacters)
{
    std::string str = "**bold**";
    Str::trim(str, "*");
    EXPECT_EQ(str, "bold");
}

// ── Copies ──────────────────────────────────────────────────────────────────────────────────────

TEST(TrimTests, CopiesMatchTheViews)
{
    for (const std::string_view input : {"", "   ", "  a b  ", "abc", "\tx\n"}) {
        EXPECT_EQ(Str::trimCopy(input), Str::trimView(input));
        EXPECT_EQ(Str::ltrimCopy(input), Str::ltrimView(input));
        EXPECT_EQ(Str::rtrimCopy(input), Str::rtrimView(input));
    }
}

TEST(TrimTests, CopyOutlivesItsSource)
{
    std::string copy;
    {
        const std::string source = "  kept  ";
        copy = Str::trimCopy(source);
    }
    EXPECT_EQ(copy, "kept");
}
