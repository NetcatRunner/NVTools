/// @file
/// @brief Converting the case of strings with NVTools::String.

#include <NVTools/String/Case.hpp>
#include <NVTools/String/Compare.hpp>

#include <cstdlib>
#include <print>
#include <string>

int main()
{
    namespace Str = NVTools::String;

    // In place: no allocation.
    std::string title = "NVTools is a C++23 library";
    Str::toUpper(title);
    std::println("{}", title);   // NVTOOLS IS A C++23 LIBRARY

    // Copies: the source is unchanged.
    const std::string key = Str::toLowerCopy("Content-Type");
    std::println("{}", key);   // content-type

    // ASCII only: the bytes of UTF-8 are kept as they are.
    std::println("{}", Str::toUpperCopy("café"));   // CAFé

    // To compare without case, prefer equalsIgnoreCase(): it does not copy.
    std::println("{}", Str::equalsIgnoreCase("Content-Type", "CONTENT-TYPE"));   // true

    return EXIT_SUCCESS;
}
