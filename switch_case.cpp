#include <cctype>
#include <cstdlib>
#include <iostream>
#include <sstream>

std::string twistCase(bool start, std::string_view data) {
    std::string text;
    text.reserve(data.size());
    bool lead = start;
    for (auto it = data.begin(); it != data.end(); ++it) {
        if (!lead)
            text += tolower(static_cast<unsigned char>(*it));
        else
            text += toupper(static_cast<unsigned char>(*it));
        if (isalpha(static_cast<unsigned char>(*it)))
            lead = !lead;
    }
    return text;
}

template <typename F> std::string apply_case(const std::string_view text, F f) {
    std::string out_text;
    for (const auto &ch : text) {
        out_text += f(static_cast<unsigned char>(ch));
    }
    return out_text;
}

int main(int argc, char **argv) {
    if (argc != 2) {
        std::cerr << "use: --upper/--lower/--lcase/--ucase" << std::endl;
        return EXIT_FAILURE;
    }
    std::string arg = argv[1];
    if (arg != "--upper" && arg != "--lower" && arg != "--lcase" && arg != "--ucase") {
        std::cerr << "use: --upper, --lower, --lcase, --ucase" << std::endl;
        return EXIT_FAILURE;
    }

    std::ostringstream stream;
    stream << std::cin.rdbuf();

    if (arg == "--lcase") {
        std::cout << apply_case(stream.str(), tolower);
        return EXIT_SUCCESS;
    }

    if (arg == "--ucase") {
        std::cout << apply_case(stream.str(), toupper);
        return EXIT_SUCCESS;
    }

    bool start = arg == "--upper" ? true : false;
    std::cout << twistCase(start, stream.str());
    return EXIT_SUCCESS;
}
