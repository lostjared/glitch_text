#include<iostream>
#include<string>
#include<cstdlib>
#include<sstream>
#include<ranges>
#include<format>

int main(int argc, char **argv) {
	std::ostringstream stream;
	stream << std::cin.rdbuf();
	if(argc == 2 && std::string(argv[1]) == "--cpp") {
		std::cout << "std::array<unsigned char, " << stream.str().length() + 1 << "> arr {";
		for(unsigned char ch : std::views::all(stream.str())) {
				std::cout << "0x" << std::format("{:02X}", ch) << ",";
		}	
		std::cout << "0x0};\n";
	} else {
		for(unsigned char ch : std::views::all(stream.str())) {
			std::cout << "0x" << std::format("{:02X}", ch) << " ";
		}
	}
	return EXIT_SUCCESS;
}

