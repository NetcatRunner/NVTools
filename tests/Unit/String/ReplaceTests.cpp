#include <NVTools/String/Replace.hpp>

#include <gtest/gtest.h>

#include <cstddef>
#include <string>
#include <string_view>

namespace Str = NVTools::String;

// ── replaceAll() ────────────────────────────────────────────────────────────────────────────────

TEST(ReplaceTests, ReplacesEveryMatchAndCountsThem)
{
    std::string str = "a-b-c";
    EXPECT_EQ(Str::replaceAll(str, "-", "+"), 2U);
    EXPECT_EQ(str, "a+b+c");
}

TEST(ReplaceTests, ReplacesWithLongerOrShorterText)
{
    std::string longer = "1,2,3";
    std::string shorter = "a::b::c";
    Str::replaceAll(longer, ",", ", ");
    Str::replaceAll(shorter, "::", ".");
    EXPECT_EQ(longer, "1, 2, 3");
    EXPECT_EQ(shorter, "a.b.c");
}

TEST(ReplaceTests, EmptyToRemovesTheMatches)
{
    std::string str = "a\r\nb\r\n";
    EXPECT_EQ(Str::replaceAll(str, "\r", ""), 2U);
    EXPECT_EQ(str, "a\nb\n");
}

TEST(ReplaceTests, MatchesDoNotOverlap)
{
    std::string str = "aaa";
    EXPECT_EQ(Str::replaceAll(str, "aa", "b"), 1U);
    EXPECT_EQ(str, "ba");
}

TEST(ReplaceTests, ToMayContainFrom)
{
    std::string str = "aba";
    EXPECT_EQ(Str::replaceAll(str, "a", "aa"), 2U);
    EXPECT_EQ(str, "aabaa");
}

TEST(ReplaceTests, NoMatchLeavesTheStringUnchanged)
{
    std::string str = "abc";
    EXPECT_EQ(Str::replaceAll(str, "x", "y"), 0U);
    EXPECT_EQ(str, "abc");

    std::string empty;
    EXPECT_EQ(Str::replaceAll(empty, "x", "y"), 0U);
    EXPECT_TRUE(empty.empty());
}

TEST(ReplaceTests, EmptyFromMatchesNothing)
{
    std::string str = "abc";
    EXPECT_EQ(Str::replaceAll(str, "", "x"), 0U);
    EXPECT_EQ(str, "abc");
}

TEST(ReplaceTests, FromAndToMayPointIntoTheString)
{
    std::string str = "ab-ab";
    const std::string_view view = str;
    EXPECT_EQ(Str::replaceAll(str, view.substr(0, 2), view.substr(2, 1)), 2U);   // "ab" -> "-"
    EXPECT_EQ(str, "---");
}

TEST(ReplaceTests, ReplacesManyMatches)
{
    constexpr std::size_t kCount = 10'000;
    std::string str(kCount, 'x');
    EXPECT_EQ(Str::replaceAll(str, "x", "yz"), kCount);
    EXPECT_EQ(str.size(), 2 * kCount);
    EXPECT_EQ(str.find('x'), std::string::npos);
}

// ── replaceAllCopy() ────────────────────────────────────────────────────────────────────────────

TEST(ReplaceTests, CopyLeavesTheSourceUnchanged)
{
    const std::string source = "a-b-c";
    EXPECT_EQ(Str::replaceAllCopy(source, "-", ""), "abc");
    EXPECT_EQ(source, "a-b-c");
}

TEST(ReplaceTests, CopyWithoutMatchIsTheSource)
{
    EXPECT_EQ(Str::replaceAllCopy("abc", "x", "y"), "abc");
    EXPECT_EQ(Str::replaceAllCopy("abc", "", "y"), "abc");
    EXPECT_EQ(Str::replaceAllCopy("", "x", "y"), "");
}

TEST(ReplaceTests, CopyMatchesReplaceAll)
{
    for (const std::string_view input : {"", "aaa", "a-b-c", "--", "x"}) {
        std::string inPlace(input);
        Str::replaceAll(inPlace, "-", "<>");
        EXPECT_EQ(Str::replaceAllCopy(input, "-", "<>"), inPlace);
    }
}

// ── replaceFirst() ──────────────────────────────────────────────────────────────────────────────

TEST(ReplaceTests, ReplaceFirstReplacesOnlyTheFirstMatch)
{
    std::string str = "a-b-c";
    EXPECT_TRUE(Str::replaceFirst(str, "-", "+"));
    EXPECT_EQ(str, "a+b-c");
}

TEST(ReplaceTests, ReplaceFirstWithoutMatchReturnsFalse)
{
    std::string str = "abc";
    EXPECT_FALSE(Str::replaceFirst(str, "x", "y"));
    EXPECT_FALSE(Str::replaceFirst(str, "", "y"));
    EXPECT_EQ(str, "abc");
}
