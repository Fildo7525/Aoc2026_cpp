#include "Day1.h"
#include <algorithm>
#include <functional>
#include <map>
#include <numeric>
#include <print>

int pt1()
{
	std::fstream input("../input", std::ios::in);
	std::string line;

	std::map<int, int> cga;

	while (std::getline(input, line)) {
		int n = std::stoi(line);
		if (cga.contains(n)) {
			cga[n]++;
		}
		else {
			cga[n] = 0;
		}
	}

	std::vector<std::pair<int, int>> value_sort(cga.begin(), cga.end());
	std::sort(value_sort.begin(), value_sort.end(), [](const auto &lhs, const auto &rhs) {
		return lhs.second > rhs.second;
	});

	std::println("Best 3: {}, {}, {}", value_sort[0].first, value_sort[1].first, value_sort[2].first);
	return std::accumulate(value_sort.begin(), value_sort.begin()+3, 1, [](const int &lhs, const std::pair<int, int> &rhs) -> int { return lhs * rhs.first; });
}

int pt2()
{
	std::fstream input("../input", std::ios::in);
	std::string line;

	std::map<int, int> cga;

	while (std::getline(input, line)) {
		int n = std::stoi(line);
		if (cga.contains(n)) {
			cga[n]++;
		}
		else {
			cga[n] = 0;
		}
	}

	std::vector<std::pair<int, int>> value_sort(cga.begin(), cga.end());
	std::sort(value_sort.begin(), value_sort.end(), [](const auto &lhs, const auto &rhs) {
		return lhs.second < rhs.second;
	});

	std::println("Best 3: {}, {}, {}", value_sort[0].first, value_sort[1].first, value_sort[2].first);
	return std::accumulate(value_sort.begin(), value_sort.begin()+3, 1, [](const int &lhs, const std::pair<int, int> &rhs) -> int { return lhs * rhs.first; });
}

int main(int argc, char *argv[])
{
	std::println("PT1 result: {}", pt1());
	std::println("PT1 result: {}", pt2());
	return 0;
}

