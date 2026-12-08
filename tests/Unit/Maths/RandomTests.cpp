#include <NVTools/Maths/Random.hpp>

#include <gtest/gtest.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <list>
#include <map>
#include <memory>
#include <numeric>
#include <ranges>
#include <set>
#include <span>
#include <type_traits>
#include <utility>
#include <vector>

namespace Maths = NVTools::Maths;

namespace {

#ifdef NDEBUG
    constexpr bool kAssertsEnabled = false;
#else
    constexpr bool kAssertsEnabled = true;
#endif

    constexpr std::uint64_t kSeed = 42;
    constexpr std::uint64_t kStandardSeed = 5489;                         // the default seed of std::mt19937_64
    constexpr int kStandardDraw = 10000;
    constexpr std::uint64_t kStandardValue = 9981545732273789042U;        // its 10000th value, fixed by the C++ standard
    constexpr int kDieFaces = 6;
    constexpr int kDraws = 60000;
    constexpr int kExpectedLow = 9000;                                    // 10000 expected per outcome
    constexpr int kExpectedHigh = 11000;
    constexpr int kManyDraws = 100000;
    constexpr double kStatisticalTolerance = 0.01;
    constexpr double kQuarter = 0.25;
    constexpr int kAllBytes = 256;
    constexpr double kHalfOfDraws = kDraws / 2.0;
    constexpr double kOnePercentOfDraws = kDraws / 100.0;

    constexpr std::array<int, 5> kGoldenDie{1, 3, 5, 1, 6};
    constexpr std::array<double, 5> kGoldenUnit{0.75515553295453897, 0.63903139385469743, 0.7521452007480266, 0.13627268363243705,
                                                0.90326896642837828};
    constexpr std::array<float, 5> kGoldenUnitFloat{0.755155504F, 0.639031351F, 0.752145171F, 0.136272669F, 0.903268933F};
    constexpr std::array<int, 10> kGoldenShuffle{1, 7, 9, 0, 3, 8, 4, 2, 5, 6};
    constexpr std::int64_t kTrillion = 1000000000000;
    constexpr std::array<std::int64_t, 5> kGoldenWide{-147748844674, -422502399200, -975539195865, 319203898769, 453420108196};

    // ── Compile time ────────────────────────────────────────────────────────────────────────────────────────────────

    static_assert(!std::is_default_constructible_v<Maths::Random>);
    static_assert(!std::is_convertible_v<std::uint64_t, Maths::Random>);   // explicit
    static_assert(std::is_copy_constructible_v<Maths::Random> && std::is_nothrow_move_constructible_v<Maths::Random>);

    template <typename T>
    concept Drawable = requires(Maths::Random random, T value) { random.uniform(value, value); };
    static_assert(Drawable<int> && Drawable<std::uint8_t> && Drawable<char> && Drawable<double> && Drawable<float>);
    static_assert(!Drawable<bool>);

    template <typename A, typename B>
    concept MixedDrawable = requires(Maths::Random random, A a, B b) { random.uniform(a, b); };
    static_assert(!MixedDrawable<int, long> && !MixedDrawable<int, double>);

    template <typename R>
    concept Shufflable = requires(Maths::Random random, R range) { random.shuffle(range); };
    static_assert(Shufflable<std::vector<int>&> && Shufflable<std::span<int>> && Shufflable<std::vector<std::unique_ptr<int>>&>);
    static_assert(!Shufflable<const std::vector<int>&> && !Shufflable<std::list<int>&>);

    // pick() of a temporary gives std::ranges::dangling, which cannot be dereferenced.
    static_assert(std::same_as<decltype(std::declval<Maths::Random&>().pick(std::vector<int>{})), std::ranges::dangling>);
    static_assert(std::same_as<decltype(std::declval<Maths::Random&>().pick(std::declval<std::vector<int>&>())), std::vector<int>::iterator>);
    static_assert(std::same_as<decltype(std::declval<Maths::Random&>().pick(std::declval<const std::vector<int>&>())),
                               std::vector<int>::const_iterator>);

    /// How many times each value of `uniform(min, max)` comes in kDraws draws.
    template <typename T>
    std::map<T, int> histogram(Maths::Random& random, T min, T max)
    {
        std::map<T, int> counts;
        for (int i = 0; i < kDraws; ++i)
            ++counts[random.uniform(min, max)];
        return counts;
    }

}

// ── Reproducibility ─────────────────────────────────────────────────────────────────────────────────────────────────

TEST(MathsRandomTests, NextFollowsTheStandardSequence)
{
    Maths::Random random{kStandardSeed};
    std::uint64_t value = 0;
    for (int i = 0; i < kStandardDraw; ++i)
        value = random.next();
    EXPECT_EQ(value, kStandardValue);
}

TEST(MathsRandomTests, GoldenValuesOfUniform)
{
    Maths::Random die{kSeed};
    Maths::Random unit{kSeed};
    Maths::Random unitFloat{kSeed};
    Maths::Random wide{kSeed};
    for (std::size_t i = 0; i < kGoldenDie.size(); ++i) {
        EXPECT_EQ(die.uniform(1, kDieFaces), kGoldenDie.at(i)) << i;
        EXPECT_EQ(unit.uniform(0.0, 1.0), kGoldenUnit.at(i)) << i;
        EXPECT_EQ(unitFloat.uniform(0.0F, 1.0F), kGoldenUnitFloat.at(i)) << i;
        EXPECT_EQ(wide.uniform(-kTrillion, kTrillion), kGoldenWide.at(i)) << i;
    }
}

TEST(MathsRandomTests, SameSeedGivesTheSameSequence)
{
    Maths::Random a{kSeed};
    Maths::Random b{kSeed};
    Maths::Random other{kSeed + 1};
    bool differs = false;
    for (int i = 0; i < kDieFaces; ++i) {
        const std::uint64_t value = a.next();
        EXPECT_EQ(value, b.next());
        differs = differs || value != other.next();
    }
    EXPECT_TRUE(differs);
}

TEST(MathsRandomTests, ACopyContinuesTheSameSequence)
{
    Maths::Random original{kSeed};
    static_cast<void>(original.next());
    Maths::Random copy = original;
    for (int i = 0; i < kDieFaces; ++i)
        EXPECT_EQ(copy.next(), original.next());
}

TEST(MathsRandomTests, FromEntropyGivesDifferentSequences)
{
    Maths::Random a = Maths::Random::fromEntropy();
    Maths::Random b = Maths::Random::fromEntropy();
    EXPECT_NE(a.next(), b.next());   // equal once in 2⁶⁴
}

// ── uniform(), integers ─────────────────────────────────────────────────────────────────────────────────────────────

TEST(MathsRandomTests, UniformDieIsFair)
{
    Maths::Random random{kSeed};
    const std::map<int, int> counts = histogram(random, 1, kDieFaces);
    ASSERT_EQ(counts.size(), static_cast<std::size_t>(kDieFaces));
    for (const auto& [face, count] : counts) {
        EXPECT_GE(face, 1);
        EXPECT_LE(face, kDieFaces);
        EXPECT_GE(count, kExpectedLow) << face;
        EXPECT_LE(count, kExpectedHigh) << face;
    }
}

TEST(MathsRandomTests, UniformIncludesBothBoundsOfANegativeRange)
{
    Maths::Random random{kSeed};
    const std::map<int, int> counts = histogram(random, -3, 3);
    EXPECT_EQ(counts.size(), 7U);
    EXPECT_EQ(counts.begin()->first, -3);
    EXPECT_EQ(counts.rbegin()->first, 3);
}

TEST(MathsRandomTests, UniformOfOneValueDoesNotDraw)
{
    Maths::Random random{kSeed};
    Maths::Random reference{kSeed};
    EXPECT_EQ(random.uniform(5, 5), 5);
    EXPECT_EQ(random.uniform(std::numeric_limits<std::int64_t>::min(), std::numeric_limits<std::int64_t>::min()),
              std::numeric_limits<std::int64_t>::min());
    EXPECT_EQ(random.next(), reference.next());
}

TEST(MathsRandomTests, UniformOverEveryByte)
{
    Maths::Random random{kSeed};
    EXPECT_EQ(histogram(random, std::numeric_limits<std::int8_t>::min(), std::numeric_limits<std::int8_t>::max()).size(),
              static_cast<std::size_t>(kAllBytes));
    EXPECT_EQ(histogram(random, std::uint8_t{0}, std::numeric_limits<std::uint8_t>::max()).size(),
              static_cast<std::size_t>(kAllBytes));
}

TEST(MathsRandomTests, UniformOverTheWholeRangeOf64Bits)
{
    Maths::Random random{kSeed};
    constexpr std::int64_t kMin = std::numeric_limits<std::int64_t>::min();
    constexpr std::int64_t kMax = std::numeric_limits<std::int64_t>::max();
    int negatives = 0;
    for (int i = 0; i < kDraws; ++i)
        negatives += random.uniform(kMin, kMax) < 0 ? 1 : 0;
    EXPECT_NEAR(negatives, kHalfOfDraws, kOnePercentOfDraws);
    const std::uint64_t full = random.uniform(std::uint64_t{0}, std::numeric_limits<std::uint64_t>::max());
    EXPECT_NE(full, random.uniform(std::uint64_t{0}, std::numeric_limits<std::uint64_t>::max()));
}

TEST(MathsRandomTests, UniformWithMinAboveMaxIsAnAssert)
{
    Maths::Random random{kSeed};
    EXPECT_DEBUG_DEATH(static_cast<void>(random.uniform(6, 1)), "min must not exceed max");
}

// ── uniform(), floating point ───────────────────────────────────────────────────────────────────────────────────────

TEST(MathsRandomTests, UniformFloatingPointStaysInTheHalfOpenRange)
{
    Maths::Random random{kSeed};
    double sum = 0;
    for (int i = 0; i < kManyDraws; ++i) {
        const double value = random.uniform(-1.0, 1.0);
        ASSERT_GE(value, -1.0);
        ASSERT_LT(value, 1.0);
        sum += value;
    }
    EXPECT_NEAR(sum / kManyDraws, 0.0, kStatisticalTolerance);
}

TEST(MathsRandomTests, UniformNeverReturnsMaxEvenAfterRounding)
{
    // One ulp wide: min + u × ulp rounds to max half of the time, which uniform() must draw again.
    constexpr double kMin = 1.0;
    const double max = std::nextafter(kMin, 2.0);
    Maths::Random random{kSeed};
    for (int i = 0; i < kDraws; ++i)
        ASSERT_EQ(random.uniform(kMin, max), kMin);
    const float maxFloat = std::nextafter(1.0F, 2.0F);
    for (int i = 0; i < kDraws; ++i)
        ASSERT_EQ(random.uniform(1.0F, maxFloat), 1.0F);
}

TEST(MathsRandomTests, UniformOverTheWholeRangeOfDouble)
{
    constexpr double kMax = std::numeric_limits<double>::max();
    Maths::Random random{kSeed};
    int negatives = 0;
    for (int i = 0; i < kDraws; ++i) {
        const double value = random.uniform(-kMax, kMax);
        ASSERT_TRUE(std::isfinite(value));
        ASSERT_LT(value, kMax);
        negatives += value < 0 ? 1 : 0;
    }
    EXPECT_NEAR(negatives, kHalfOfDraws, kOnePercentOfDraws);
}

TEST(MathsRandomTests, UniformFloatingPointOfOneValueDoesNotDraw)
{
    Maths::Random random{kSeed};
    Maths::Random reference{kSeed};
    EXPECT_EQ(random.uniform(2.5, 2.5), 2.5);
    EXPECT_EQ(random.next(), reference.next());
}

TEST(MathsRandomTests, UniformFloatingPointWithBadBoundsIsAnAssert)
{
    if (!kAssertsEnabled)
        GTEST_SKIP() << "assert() is disabled in this build";   // else an endless loop: no value is below max
    Maths::Random random{kSeed};
    EXPECT_DEATH(static_cast<void>(random.uniform(1.0, 0.0)), "min <= max");
    EXPECT_DEATH(static_cast<void>(random.uniform(0.0, std::numeric_limits<double>::infinity())), "finite bounds");
    EXPECT_DEATH(static_cast<void>(random.uniform(std::numeric_limits<double>::quiet_NaN(), 1.0)), "finite bounds");
}

// ── chance() ────────────────────────────────────────────────────────────────────────────────────────────────────────

TEST(MathsRandomTests, ChanceMatchesItsProbability)
{
    Maths::Random random{kSeed};
    int hits = 0;
    for (int i = 0; i < kManyDraws; ++i)
        hits += random.chance(kQuarter) ? 1 : 0;
    EXPECT_NEAR(static_cast<double>(hits) / kManyDraws, kQuarter, kStatisticalTolerance);
}

TEST(MathsRandomTests, ChanceAtTheLimitsIsCertainAndDoesNotDraw)
{
    Maths::Random random{kSeed};
    Maths::Random reference{kSeed};
    EXPECT_FALSE(random.chance(0.0));
    EXPECT_FALSE(random.chance(-1.0));
    EXPECT_FALSE(random.chance(std::numeric_limits<double>::quiet_NaN()));
    EXPECT_TRUE(random.chance(1.0));
    EXPECT_TRUE(random.chance(2.0));
    EXPECT_TRUE(random.chance(std::numeric_limits<double>::infinity()));
    EXPECT_EQ(random.next(), reference.next());
}

TEST(MathsRandomTests, ChanceOfTheSmallestProbabilityIsAlmostNeverTrue)
{
    Maths::Random random{kSeed};
    for (int i = 0; i < kDraws; ++i)
        ASSERT_FALSE(random.chance(std::numeric_limits<double>::denorm_min()));
}

// ── shuffle() ───────────────────────────────────────────────────────────────────────────────────────────────────────

TEST(MathsRandomTests, ShuffleGoldenOrder)
{
    Maths::Random random{kSeed};
    std::array<int, kGoldenShuffle.size()> values{};
    std::ranges::iota(values, 0);
    random.shuffle(values);
    EXPECT_EQ(values, kGoldenShuffle);
}

TEST(MathsRandomTests, ShuffleKeepsTheElements)
{
    Maths::Random random{kSeed};
    std::vector<int> values(kAllBytes);
    std::ranges::iota(values, 0);
    random.shuffle(values);
    EXPECT_FALSE(std::ranges::is_sorted(values));
    std::ranges::sort(values);
    EXPECT_EQ(values.front(), 0);
    EXPECT_EQ(std::ranges::adjacent_find(values, [](int a, int b) { return b != a + 1; }), values.end());
}

TEST(MathsRandomTests, ShuffleGivesEveryOrderEqually)
{
    Maths::Random random{kSeed};
    std::map<std::array<int, 3>, int> counts;
    for (int i = 0; i < kDraws; ++i) {
        std::array<int, 3> values{1, 2, 3};
        random.shuffle(values);
        ++counts[values];
    }
    ASSERT_EQ(counts.size(), 6U);
    for (const auto& [order, count] : counts) {
        EXPECT_GE(count, kExpectedLow);
        EXPECT_LE(count, kExpectedHigh);
    }
}

TEST(MathsRandomTests, ShuffleOfZeroOrOneElement)
{
    Maths::Random random{kSeed};
    Maths::Random reference{kSeed};
    std::vector<int> empty;
    random.shuffle(empty);
    std::array<int, 1> one{kDieFaces};
    random.shuffle(one);
    EXPECT_TRUE(empty.empty());
    EXPECT_EQ(one[0], kDieFaces);
    EXPECT_EQ(random.next(), reference.next());   // nothing drawn
}

TEST(MathsRandomTests, ShuffleTakesViewsAndMoveOnlyElements)
{
    Maths::Random random{kSeed};
    std::vector<int> values(kDieFaces);
    std::ranges::iota(values, 1);   // 1 … 6
    random.shuffle(std::span(values).first(3));   // only the first half
    EXPECT_EQ((std::set<int>(values.begin(), values.begin() + 3)), (std::set<int>{1, 2, 3}));
    EXPECT_EQ((std::vector<int>(values.begin() + 3, values.end())), (std::vector<int>{4, 5, 6}));

    std::vector<std::unique_ptr<int>> owners;
    owners.reserve(kDieFaces);
    for (int i = 0; i < kDieFaces; ++i)
        owners.push_back(std::make_unique<int>(i));
    random.shuffle(owners);
    EXPECT_TRUE(std::ranges::all_of(owners, [](const std::unique_ptr<int>& owner) { return owner != nullptr; }));
}

// ── pick() ──────────────────────────────────────────────────────────────────────────────────────────────────────────

TEST(MathsRandomTests, PickOfAnEmptyRangeIsItsEnd)
{
    Maths::Random random{kSeed};
    std::vector<int> empty;
    EXPECT_EQ(random.pick(empty), empty.end());
}

TEST(MathsRandomTests, PickChoosesEveryElementEqually)
{
    Maths::Random random{kSeed};
    const std::array<int, kDieFaces> faces{1, 2, 3, 4, 5, 6};
    std::map<int, int> counts;
    for (int i = 0; i < kDraws; ++i)
        ++counts[*random.pick(faces)];
    ASSERT_EQ(counts.size(), static_cast<std::size_t>(kDieFaces));
    for (const auto& [face, count] : counts) {
        EXPECT_GE(count, kExpectedLow) << face;
        EXPECT_LE(count, kExpectedHigh) << face;
    }
}

TEST(MathsRandomTests, PickGivesAWritableIterator)
{
    Maths::Random random{kSeed};
    std::vector<int> values{0, 0, 0};
    *random.pick(values) = 1;
    EXPECT_EQ(std::ranges::count(values, 1), 1);
}
