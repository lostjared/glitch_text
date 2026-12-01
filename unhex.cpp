#include <cerrno>
#include <cstdlib>
#include <iostream>
#include <optional>
#include <sstream>
#include <string>

std::optional<unsigned int> unhex(const std::string &text) {
    unsigned int value = 0;
    auto pos = text.find("0x");
    if (pos == std::string::npos)
        pos = text.find("0X");
    if (pos == std::string::npos)
        return std::nullopt;
    std::string hex_code = text.substr(2, text.length() - 2);
    errno = 0;
    char *ptr = nullptr;
    long val = std::strtol(hex_code.c_str(), &ptr, 16);
    if (errno == ERANGE || ptr == hex_code.c_str() || *ptr != '\0' || val < 0) {
        std::cerr << "Error converting to string from integer." << std::endl;
        return std::nullopt;
    }
    return static_cast<unsigned int>(val);
}

int main(void) {
    std::ostringstream stream;
    stream << std::cin.rdbuf();
    std::istringstream text{stream.str()};
    std::string token;
    while (!text.eof()) {
        text >> token;
        if (text) {
            auto undo = unhex(token);
            if (undo) {
                std::cout << static_cast<char>(*undo);
            }
        }
    }
    std::cout << std::endl;
    return EXIT_SUCCESS;
}
