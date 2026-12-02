#include "Day2.h"
#include <algorithm>
#include <cstdlib>
#include <execution>
#include <print>
#include <pstl/glue_algorithm_defs.h>
#include <string_view>
#include <cmath>

constexpr std::string_view colors{"roygbv"};

void move(std::string_view::iterator &p)
{
	if (p == colors.end() - 1) {
		p = colors.begin();
		return;
	}
	++p;
}

template<typename T>
T abs_diff(T current, T b) {
	return current > b ? colors.size() - current + b : b - current;
}

char getFurthest(const char current, std::string &str)
{
	auto dist = [&current] (const char lhs, const char rhs) {
		size_t s1 = colors.find(current);
		size_t s_lhs = colors.find(lhs);
		size_t s_rhs = colors.find(rhs);

		auto diff_lhs = abs_diff(s1, s_lhs);
		auto diff_rhs = abs_diff(s1, s_rhs);

		diff_lhs = (diff_lhs == 0 ? 6 : diff_lhs);
		diff_rhs = (diff_rhs == 0 ? 6 : diff_rhs);

		return diff_lhs > diff_rhs;
	};

	std::sort(std::execution::par, str.begin(), str.end(), dist);
	return str.front();
}

int pt1()
{
	std::fstream input("../input", std::ios::in);
	std::string line;

	while (std::getline(input, line)) {
		auto p = colors.begin();

		size_t totalSteps{0};

		for(const auto &c : line) {
			size_t localSteps{0};
			while (true) {
				move(p);
				++localSteps;

				if (c == *p) {
					totalSteps += localSteps;
					// std::println("For letter {} steps: {}", c, localSteps);
					break;
				}
			}
		}

		std::println("Total steps: {}", totalSteps);
	}

	return 0;
}

int pt2()
{
	std::fstream input("../input", std::ios::in);
	std::string line;

	while (std::getline(input, line)) {
		std::println("Original line: {}", line);
		auto p = colors.begin();
		std::string reordered;
		reordered.reserve(line.size());

		size_t totalSteps{0};
		char c = colors.front();

		while (true) {
			if (line.empty()) {
				break;
			}

			c = getFurthest(c, line);
			reordered.push_back(c);

			line.erase(0, 1);

			size_t localSteps{0};
			while (true) {
				move(p);
				++localSteps;

				if (c == *p) {
					totalSteps += localSteps;
					// std::println("For letter {} steps: {}", c, localSteps);
					break;
				}
			}
		}

		std::println("Reordered line: {}", reordered);
		std::println("Total steps: {}", totalSteps);
		std::println("");
	}

	return 0;
}

int main(int argc, char *argv[])
{
	// pt1();
	pt2();
}

