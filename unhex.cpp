#include <cerrno>
#include <charconv>
#include <cstdlib>
#include <iostream>
#include <optional>
#include <ranges>
#include <string>
#include <string_view>

std::optional<unsigned int> unhex(std::string_view text) {
    if (!text.starts_with("0x") && !text.starts_with("0X"))
        return std::nullopt;
    text.remove_prefix(2);
    unsigned int v = 0;
    auto [c, ec] = std::from_chars(text.data(), text.data() + text.size(), v, 16);
    if (ec != std::errc{} || c != text.data() + text.size() || v > 0xFF)
        return std::nullopt;
    return v;
}

int main(void) {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::string token;
    for (const auto &token : std::views::istream<std::string>(std::cin)) {
        if (auto value = unhex(token))
            std::cout.put(static_cast<char>(*value));
    }
    return EXIT_SUCCESS;
}
