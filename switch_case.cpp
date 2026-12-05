#include <cctype>
#include <cstdlib>
#include <iostream>
#include <ranges>
#include <sstream>
#include <string>
#include <string_view>

void twistCase(bool start, std::istream &in, std::ostream &out) {
    char ch;
    while (in.get(ch)) {
        unsigned char c = static_cast<unsigned char>(ch);
        out.put(static_cast<char>(start ? std::toupper(c) : std::tolower(c)));
        if (std::isalpha(c))
            start = !start;
    }
}

template <typename F> std::string apply_case(const std::string_view text, F f) {
    return text | std::views::transform([&](unsigned char ch) { return static_cast<char>(f(ch)); }) | std::ranges::to<std::string>();
}

template <typename F> void apply_case_stream(std::istream &in, std::ostream &out, F f) {
    auto chars = std::ranges::subrange(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());

    std::ranges::copy(chars | std::views::transform([&](unsigned char ch) { return static_cast<char>(f(ch)); }), std::ostreambuf_iterator<char>(out));
}

int main(int argc, char **argv) {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    if (argc != 2) {
        std::cerr << "use: --upper/--lower/--lcase/--ucase" << std::endl;
        return EXIT_FAILURE;
    }
    std::string_view arg = argv[1];
    if (arg != "--upper" && arg != "--lower" && arg != "--lcase" && arg != "--ucase") {
        std::cerr << "use: --upper, --lower, --lcase, --ucase" << std::endl;
        return EXIT_FAILURE;
    }

    if (arg == "--lcase") {
        apply_case_stream(std::cin, std::cout, [](unsigned char ch) { return std::tolower(ch); });
        return EXIT_SUCCESS;
    }

    if (arg == "--ucase") {
        apply_case_stream(std::cin, std::cout, [](unsigned char ch) { return std::toupper(ch); });
        return EXIT_SUCCESS;
    }
    twistCase(arg == "--upper", std::cin, std::cout);
    return EXIT_SUCCESS;
}
