#include <NVTools/String/Split.hpp>

#include <gtest/gtest.h>

#include <string>
#include <string_view>
#include <vector>

namespace Str = NVTools::String;

namespace {

    using Views = std::vector<std::string_view>;
    using Strings = std::vector<std::string>;

}

// ── split() ─────────────────────────────────────────────────────────────────────────────────────

TEST(SplitTests, SplitsOnOneDelimiter)
{
    EXPECT_EQ(Str::split("a,b,c", ","), (Views{"a", "b", "c"}));
}

TEST(SplitTests, EveryCharacterOfDelimitersSplits)
{
    EXPECT_EQ(Str::split("a b,c;d", " ,;"), (Views{"a", "b", "c", "d"}));
}

TEST(SplitTests, SkipsEmptyParts)
{
    EXPECT_EQ(Str::split("a,,b", ","), (Views{"a", "b"}));
    EXPECT_EQ(Str::split(",a,", ","), (Views{"a"}));
    EXPECT_EQ(Str::split("  a   b  ", " "), (Views{"a", "b"}));
}

TEST(SplitTests, ReturnsNothingForEmptyOrDelimiterOnlyInput)
{
    EXPECT_TRUE(Str::split("", ",").empty());
    EXPECT_TRUE(Str::split(",,,", ",").empty());
}

TEST(SplitTests, KeepsTheWholeStringWithoutDelimiters)
{
    EXPECT_EQ(Str::split("abc", ","), (Views{"abc"}));
    EXPECT_EQ(Str::split("a,b", ""), (Views{"a,b"}));
}

TEST(SplitTests, ViewsPointIntoTheSource)
{
    const std::string source = "left right";
    const Views parts = Str::split(source, " ");
    ASSERT_EQ(parts.size(), 2U);
    EXPECT_EQ(parts[0].data(), source.data());
    EXPECT_EQ(parts[1].data(), std::string_view(source).substr(5).data());
}

// ── splitString() ───────────────────────────────────────────────────────────────────────────────

TEST(SplitTests, SplitStringMatchesSplit)
{
    EXPECT_EQ(Str::splitString(" a,,b c ", " ,"), (Strings{"a", "b", "c"}));
    EXPECT_TRUE(Str::splitString("", ",").empty());
}

TEST(SplitTests, SplitStringOutlivesItsSource)
{
    Strings parts;
    {
        const std::string source = "x y";
        parts = Str::splitString(source, " ");
    }
    EXPECT_EQ(parts, (Strings{"x", "y"}));
}

// ── splitQuoted() ───────────────────────────────────────────────────────────────────────────────

TEST(SplitTests, QuotedPartKeepsItsDelimiters)
{
    EXPECT_EQ(Str::splitQuoted(R"(run "my file" now)", " "), (Strings{"run", "my file", "now"}));
}

TEST(SplitTests, QuotesAreRemovedInsideAPart)
{
    EXPECT_EQ(Str::splitQuoted(R"(x"y z"w)", " "), (Strings{"xy zw"}));
}

TEST(SplitTests, EmptyQuotesGiveAnEmptyPart)
{
    EXPECT_EQ(Str::splitQuoted(R"("" x)", " "), (Strings{"", "x"}));
}

TEST(SplitTests, UnclosedQuoteRunsToTheEnd)
{
    EXPECT_EQ(Str::splitQuoted(R"(a "b c)", " "), (Strings{"a", "b c"}));
}

TEST(SplitTests, QuoteCharacterIsConfigurable)
{
    EXPECT_EQ(Str::splitQuoted("a 'b c' d", " ", '\''), (Strings{"a", "b c", "d"}));
}

TEST(SplitTests, SplitQuotedWithoutQuotesMatchesSplitString)
{
    EXPECT_EQ(Str::splitQuoted(" a,,b ", " ,"), Str::splitString(" a,,b ", " ,"));
}
