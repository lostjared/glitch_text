#include <algorithm>
#include <cstdlib>
#include <format>
#include <iostream>
#include <iterator>
#include <ranges>
#include <string>
#include <string_view>

template <std::ranges::input_range R> void print_hex(R &&range, const char *seperator) {
    std::ranges::copy(range | std::views::transform([](unsigned char ch) { return std::format("0x{:02X}", ch); }), std::ostream_iterator<std::string>(std::cout, seperator));
}

int main(int argc, char **argv) {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::string_view arg = argc == 2 ? argv[1] : "";
    bool reverse = arg == "--rev" || arg == "--rev-cpp";
    bool cpp_src = arg == "--cpp" || arg == "--rev-cpp";
    if (argc > 2 || (argc == 2 && !reverse && !cpp_src)) {
        std::cerr << "Error invalid argument use: --rev/--cpp/--rev-cpp\n";
        return EXIT_FAILURE;
    }
    const char *sep = cpp_src ? "," : " ";
    if (cpp_src) {
        std::cout << "unsigned char arr[] = {";
    }
    auto ch = std::ranges::subrange(std::istreambuf_iterator<char>(std::cin), std::istreambuf_iterator<char>());
    if (reverse) {
        auto r = ch | std::ranges::to<std::string>();
        print_hex(r | std::views::reverse, sep);
    } else
        print_hex(ch, sep);

    if (cpp_src) {
        std::cout << "0x0};\n";
    }
    return EXIT_SUCCESS;
}
