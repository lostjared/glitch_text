#include <algorithm>
#include <cctype>
#include <chrono>
#include <cstdlib>
#include <iostream>
#include <ranges>
#include <string>
#include <string_view>
#include <thread>
#include <vector>

void echo_chunk(const std::string &text) {
    for (auto c : text | std::views::chunk(16)) {
        std::cout.write(std::ranges::data(c), static_cast<std::streamsize>(std::ranges::size(c)));
        std::cout.flush();
    }
    std::cout.put(' ');
}

void echo_text(std::vector<std::string> &v, const std::size_t delay) {
    for (auto &i : v) {
        echo_chunk(i);
        if (delay > 0)
            std::this_thread::sleep_for(std::chrono::microseconds(delay));
    }
}

std::vector<std::string> split_words(std::istream &in) {
    std::string word;
    std::vector<std::string> v;
    char c;
    while (in.get(c)) {
        unsigned char ch = static_cast<unsigned char>(c);
        if (isalnum(ch)) {
            word += ch;
        } else {
            if (word.length() > 0) {
                v.push_back(word);
                word.clear();
            }
        }
    }
    if (!word.empty()) {
        v.push_back(word);
    }
    return v;
}

int main(int argc, char **argv) {
    if (argc != 2) {
        std::cerr << "Use: " << argv[0] << " delay" << std::endl;
        return EXIT_FAILURE;
    }
    auto val = std::stoi(argv[1]);
    auto words = split_words(std::cin);
    while (1) {
        echo_text(words, static_cast<std::size_t>(val));
    }
    return EXIT_SUCCESS;
}
