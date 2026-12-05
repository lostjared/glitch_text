#include <algorithm>
#include <cstdlib>
#include <generator>
#include <iostream>
#include <iterator>
#include <random>
#include <ranges>
#include <string>
#include <cctype>

std::random_device rd;
std::mt19937 gen(rd());

void shuffle_word(std::string &value) {
    if (value.size() >= 4) {
        std::ranges::shuffle(std::ranges::subrange(value.begin() + 1, value.end() - 1), gen);
    }
}

std::generator<std::string> split_words(std::istream &in) {
    std::string word;
    char c;
    while (in.get(c)) {
        unsigned char ch = static_cast<unsigned char>(c);
        if (isalnum(ch)) {
            word += ch;
        } else {
            if (word.length() > 0) {
                shuffle_word(word);
                co_yield word;
                word.clear();
            }
        }
    }
    if (!word.empty()) {
        shuffle_word(word);
        co_yield word;
    }
}

int main(int argc, char **argv) {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::ranges::copy(split_words(std::cin) | std::views::join_with(' '), std::ostreambuf_iterator<char>(std::cout));
    std::cout.put('\n');
    return EXIT_SUCCESS;
}
