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

std::string twistCase(bool &start, std::string_view v) {
    std::string text;
    for (auto &ch : v) {
        unsigned char c = static_cast<unsigned char>(ch);
        if (start)
            text += toupper(c);
        else
            text += tolower(c);
        if (isalpha(c))
            start = !start;
    }
    return text;
}

void echo_chunk(const std::string &text) {
    for (auto c : text | std::views::chunk(16)) {
        std::cout.write(std::ranges::data(c), static_cast<std::streamsize>(std::ranges::size(c)));
        std::cout.flush();
    }
    std::cout.put(' ');
}

void echo_text(bool lead, std::vector<std::string> &v, const std::size_t delay) {
    for (auto &i : v) {
        std::string buf = twistCase(lead, i);
        echo_chunk(buf);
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
        if (isalpha(ch) || isdigit(ch)) {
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
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    if (argc != 3) {
        std::cerr << "Use: " << argv[0] << " --upper delay" << std::endl;
        std::cerr << "Or: " << argv[0] << " --lower delay" << std::endl;
        return EXIT_FAILURE;
    }
    bool lead = false;
    std::string arg_val = argv[1];
    if (arg_val == "--upper")
        lead = true;
    else if (arg_val == "--lower")
        lead = false;
    else {
        std::cerr << "Error  invalid argument." << std::endl;
        return EXIT_FAILURE;
    }
    char *ptr = nullptr;
    errno = 0;
    long val = std::strtol(argv[2], &ptr, 10);
    if (errno == ERANGE || ptr == argv[2] || *ptr != '\0' || val < 0) {
        std::cerr << "Error converting to string from integer." << std::endl;
        return EXIT_FAILURE;
    }
    std::random_device rd;
    std::mt19937 gen(rd());
    std::vector<std::string> words = split_words(std::cin);
    if (words.empty())
        return EXIT_SUCCESS;
    while (1) {
        std::ranges::shuffle(words, gen);
        echo_text(lead, words, val);
        lead = !lead;
    }
    return EXIT_SUCCESS;
}
