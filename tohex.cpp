#include <cstdlib>
#include <format>
#include <iostream>
#include <ranges>
#include <sstream>
#include <string>

int main(int argc, char **argv) {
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
        std::ostringstream stream;
        stream << std::cin.rdbuf();
        std::cout << argc << "!\n";
        for (unsigned char ch : std::views::all(stream.str())) {
            std::cout << "0x" << std::format("{:02X}", ch) << " ";
        }
    }
    return EXIT_SUCCESS;
}
