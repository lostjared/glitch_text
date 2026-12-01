#include <algorithm>
#include <cctype>
#include <chrono>
#include <cstdlib>
#include <errno.h>
#include <iostream>
#include <random>
#include <ranges>
#include <sstream>
#include <string>
#include <string_view>
#include <thread>
#include <vector>

void echo_text(std::string_view text, const std::size_t delayUs, const std::size_t chunkSize) {
    for (std::size_t i = 0; i < text.size(); i += chunkSize) {
        std::string_view slice = text.substr(i, chunkSize);
        std::cout.write(slice.data(), static_cast<std::streamsize>(slice.size()));
        std::cout.flush();
        if (delayUs > 0) {
            std::this_thread::sleep_for(std::chrono::microseconds(delayUs));
        }
    }
}

int main(int argc, char **argv) {
    if (argc != 2) {
        std::cerr << "Use: " << argv[0] << " delay" << std::endl;
        return EXIT_FAILURE;
    }
    char *ptr = nullptr;
    errno = 0;
    long val = std::strtol(argv[1], &ptr, 10);
    if (errno == ERANGE || ptr == argv[1] || *ptr != '\0' || val < 0) {
        std::cerr << "Error converting to string from integer." << std::endl;
        return EXIT_FAILURE;
    }
    std::ostringstream stream;
    stream << std::cin.rdbuf();
    static char outBuffer[65536];
    std::cout.rdbuf()->pubsetbuf(outBuffer, sizeof(outBuffer));
    std::string output_text = stream.str();

    while (1) {
        echo_text(output_text, val, 16);
    }

    return EXIT_SUCCESS;
}
