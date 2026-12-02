#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <random>
#include <ranges>
#include <sstream>
#include <string>
#include <vector>

std::vector<std::string> split_words(std::string_view words) {
    std::vector<std::string> v;
    std::string word;
    for (auto it = words.begin(); it != words.end(); ++it) {
        unsigned char ch = static_cast<unsigned char>(*it);
        if (isalpha(ch) || isdigit(ch)) {
            word += *it;
        } else {
            if (word.length() > 0) {
                v.push_back(word);
                word.clear();
            }
        }
    }
    if (!word.empty()) {
        v.push_back(word);
        word.clear();
    }
    return v;
}

int main(void) {
    std::ostringstream stream;
    stream << std::cin.rdbuf();
    std::string text = stream.str();
    if (text.empty())
        return EXIT_SUCCESS;
    auto words = split_words(text);
    std::random_device rd;
    std::mt19937 rng(rd());
    std::ranges::shuffle(words, rng);
    for (auto &i : std::views::all(words)) {
        std::cout << i << " ";
    }
    std::cout << std::endl;
    return EXIT_SUCCESS;
}
