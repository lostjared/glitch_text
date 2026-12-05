#include <cstdlib>
#include <format>
#include <iostream>
#include <ranges>
#include <sstream>
#include <string>

int main(int argc, char **argv) {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    if (argc == 2) {
        if (std::string(argv[1]) == "--cpp") {
            std::ostringstream stream;
            stream << std::cin.rdbuf();
            std::cout << "std::array<unsigned char, " << stream.str().length() + 1 << "> arr {";
            for (unsigned char ch : std::views::all(stream.str())) {
                std::cout << "0x" << std::format("{:02X}", ch) << ",";
            }
            std::cout << "0x0};\n";
            return EXIT_SUCCESS;
        } else {
            std::cerr << "Error invalid argument.\n";
            return EXIT_FAILURE;
        }
    } else {
        char ch;
        while (std::cin.get(ch)) {
            std::cout << "0x" << std::format("{:02X}", ch) << " ";
        }
    }
    return EXIT_SUCCESS;
}
