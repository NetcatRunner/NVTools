/// @file
/// @brief Maths::Random, a seeded random number generator: the same seed gives the same output on every platform.

#include <NVTools/Maths/Random.hpp>

#include <array>
#include <cstdint>
#include <cstdlib>
#include <print>
#include <string_view>

int main()
{
    namespace Maths = NVTools::Maths;

    // A fixed seed replays the same game: five rolls of a die.
    constexpr std::uint64_t kSeed = 2026;
    constexpr int kFaces = 6;
    Maths::Random random{kSeed};
    constexpr int kRolls = 5;
    for (int roll = 0; roll < kRolls; ++roll)
        std::print("{} ", random.uniform(1, kFaces));   // 6 1 4 3 3
    std::println("");

    // A spawn position in [0, 100) × [0, 50), and a critical hit one time in ten.
    constexpr double kWidth = 100.0;
    constexpr double kHeight = 50.0;
    constexpr double kCritical = 0.1;
    const double x = random.uniform(0.0, kWidth);
    const double y = random.uniform(0.0, kHeight);
    std::println("{:.2f} {:.2f} {}", x, y, random.chance(kCritical));   // 69.19 14.54 false

    // Shuffle a deck, then deal a random card from it.
    std::array<std::string_view, 4> deck{"ace", "king", "queen", "jack"};
    random.shuffle(deck);
    std::println("{} {} {} {}", deck[0], deck[1], deck[2], deck[3]);   // jack king queen ace
    std::println("{}", *random.pick(deck));                             // king

    // A different sequence on each run, for when reproducibility does not matter: no output to compare here.
    Maths::Random unpredictable = Maths::Random::fromEntropy();
    static_cast<void>(unpredictable.uniform(1, kFaces));

    return EXIT_SUCCESS;
}
