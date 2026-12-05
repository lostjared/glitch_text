#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <random>
#include <ranges>
#include <sstream>
#include <string>
#include <vector>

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

int main(void) {
    auto words = split_words(std::cin);
    std::random_device rd;
    std::mt19937 rng(rd());
    std::ranges::shuffle(words, rng);
    for (auto &i : words) {
        std::cout << i << " ";
    }
    std::cout << std::endl;
    return EXIT_SUCCESS;
}
