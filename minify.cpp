#include<iostream>
#include<string>
#include<cstdlib>

void minify(std::istream &in, std::ostream &out) {
	char ch;
	bool sep = false;
	while(in.get(ch)) {
		if(isspace(static_cast<unsigned char>(ch))) {
			if(sep == false) {
				out.put(' ');
				sep = true;
				continue;
			} else continue;
		} else {
			sep = false;
		}
		out.put(ch);
	}
}


int main(void) {
	minify(std::cin, std::cout);
	return EXIT_SUCCESS;
}

