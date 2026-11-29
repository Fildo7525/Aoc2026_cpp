#include "Day1.h"
#include <functional>
#include <print>

int main(int argc, char *argv[])
{
	std::fstream input("../input", std::ios::in);

	std::string line;
	long long int shift = 0;

	while (std::getline(input, line)) {

		if (line[0] == '-') {
			shift -= std::stoll(line.substr(1));
		}
		else {
			shift += std::stoll(line.substr(1));
		}
	}

	std::println("Sum shift: {}", shift);

	return 0;
}

