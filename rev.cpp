#include <cstdlib>
#include <iostream>
#include <ranges>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    auto t = std::ranges::subrange(std::istreambuf_iterator<char>(std::cin), std::istreambuf_iterator<char>()) | std::ranges::to<std::string>();
    std::ranges::copy(t | std::views::reverse, std::ostreambuf_iterator<char>(std::cout));
    return EXIT_SUCCESS;
}
