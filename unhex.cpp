#include <cerrno>
#include <cstdlib>
#include <iostream>
#include <optional>
#include <sstream>
#include <string>

std::optional<unsigned int> unhex(const std::string &text) {
    if (!text.starts_with("0x") && !text.starts_with("0X"))
        return std::nullopt;
    std::string hex_code = text.substr(2);
    errno = 0;
    char *ptr = nullptr;
    long val = std::strtol(hex_code.c_str(), &ptr, 16);
    if (errno == ERANGE || ptr == hex_code.c_str() || *ptr != '\0' || val < 0 || val > 0xFF) {
        std::cerr << "Invalid Hex byte" << std::endl;
        return std::nullopt;
    }
    return static_cast<unsigned int>(val);
}

int main(void) {
    std::ostringstream stream;
    stream << std::cin.rdbuf();
    std::istringstream text{stream.str()};
    std::string token;
    while (text >> token) {
        auto undo = unhex(token);
        if (undo) {
            std::cout << static_cast<char>(*undo);
        }
    }
    return EXIT_SUCCESS;
}
