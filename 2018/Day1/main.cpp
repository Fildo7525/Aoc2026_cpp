#include "Day1.h"
#include <print>
#include <unordered_set>

int pt1()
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

	return shift;
}

int pt2()
{
	std::fstream input("../input", std::ios::in);

	long long int shift = 0;
	std::vector<long long int> shifts;
	std::unordered_set<long long int> frequencies;
	frequencies.insert(shift);

	auto iter_offset = 0;

	std::string line;
	while (true) {
		int localShift = 0;
		if (std::getline(input, line)) {
			if (line[0] == '-') {
				shifts.push_back(-1ll * std::stoll(line.substr(1)));
			}
			else {
				shifts.push_back(std::stoll(line.substr(1)));
			}
			localShift = shifts.back();
		}
		else {
			localShift = *(shifts.begin() + iter_offset);
			iter_offset++;
			if (iter_offset == shifts.size()) {
				iter_offset = 0;
			}
		}

		shift += localShift;
		if (frequencies.contains(shift)) {
			std::println("Sum shift: {}", shift);
			return shift;
		}

		frequencies.emplace(shift);
	}

	std::println("Sum shift: {}", shift);

	return 0;
}

int main(int argc, char *argv[])
{
	// pt1();
	pt2();
}

