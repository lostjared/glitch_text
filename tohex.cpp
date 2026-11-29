#include<iostream>
#include<string>
#include<cstdlib>
#include<sstream>
#include<ranges>
#include<format>

int main() {

	std::ostringstream stream;
	stream << std::cin.rdbuf();
	for(unsigned char ch : std::views::all(stream.str())) {
		std::cout << "0x" << std::format("{:02X}", ch) << " ";
	}
	return EXIT_SUCCESS;
}

