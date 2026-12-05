#include <cctype>
#include <cstdlib>
#include <iostream>
#include <ranges>
#include <sstream>
#include <string>
#include <string_view>

std::string twistCase(bool start, std::string_view data) {
    std::string text;
    text.reserve(data.size());
    for (unsigned char ch : data) {
        text += static_cast<char>(start ? std::toupper(ch) : std::tolower(ch));
        if (std::isalpha(ch))
            start = !start;
    }
    return text;
}

template <typename F> std::string apply_case(const std::string_view text, F f) {
    return text | std::views::transform([&](unsigned char ch) { return static_cast<char>(f(ch)); }) | std::ranges::to<std::string>();
}

int main(int argc, char **argv) {
    if (argc != 2) {
        std::cerr << "use: --upper/--lower/--lcase/--ucase" << std::endl;
        return EXIT_FAILURE;
    }
    std::string_view arg = argv[1];
    if (arg != "--upper" && arg != "--lower" && arg != "--lcase" && arg != "--ucase") {
        std::cerr << "use: --upper, --lower, --lcase, --ucase" << std::endl;
        return EXIT_FAILURE;
    }

    std::ostringstream stream;
    stream << std::cin.rdbuf();

    if (arg == "--lcase") {
        std::cout << apply_case(stream.str(), [](unsigned char ch) { return std::tolower(ch); });
        return EXIT_SUCCESS;
    }

    if (arg == "--ucase") {
        std::cout << apply_case(stream.str(), [](unsigned char ch) { return std::toupper(ch); });

        return EXIT_SUCCESS;
    }

    std::cout << twistCase(arg == "--upper", stream.str());
    return EXIT_SUCCESS;
}
