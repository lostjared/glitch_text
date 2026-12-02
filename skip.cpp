#include <iostream>
#include <string>

void streamSkipSpace(std::istream &in, std::ostream &out) {
    char ch = '\0';
    bool inSpace = false;

    while (in.get(ch)) {
        if (ch == ' ' || ch == '\n' || ch == '\r' || ch == '\t') {
            if (!inSpace) {
                out.put(' ');
                inSpace = true;
            }
        } else {
            out.put(ch);
            inSpace = false;
        }
    }
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    streamSkipSpace(std::cin, std::cout);
    return 0;
}
