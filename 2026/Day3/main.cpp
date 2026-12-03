#include "Day3.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <unordered_set>
#include <print>
#include <string>
#include <filesystem>

namespace fs = std::filesystem;

int pt1()
{
	fs::path path("../input");
	if (!fs::exists(path)) {
		std::println("Path: {} does not exist", path);
	}

	std::println("Analysing file: ", path);
	std::fstream input(path, std::ios::in);

	std::vector<std::string> forest;

	std::string line;
	while (std::getline(input, line)) {
		forest.push_back(line);
	}

	// std::println("{}", forest);
	std::size_t squareCount{};

	for(int y = 0; y < forest.size(); y++) {
		std::println("{}", forest[y]);
		const auto &treeLine = forest[y];

		for(int x = 0; x < treeLine.length(); x++) {
			if (forest[y][x] != '#') {
				continue;
			}

			for(int z = x+1; z < treeLine.length(); z++) {
				if (forest[y][z] != '#') {
					continue;
				}

				auto diff = z - x;

				if (y + diff >= forest.size()) {
					continue;
				}

				if (forest[y + diff][x] == '#'
					&& forest[y + diff][z] == '#')
				{
					++squareCount;
				}
			}
		}
	}

	std::println("Square count: {}\n", squareCount);

	return squareCount;
}

struct Point
{
	int x;
	int y;

	Point(const int &x = 0, const int &y = 0)
		: x(x)
		, y(y)
	{}

	Point abs()
	{
		x = std::abs(x);
		y = std::abs(y);

		return Point(x, y);
	}

	int norm() const
	{
		return std::sqrt(x*x +y*y);
	}

	int dist(Point rhs) const
	{
		return (x - rhs.x) * (x - rhs.x) + (y - rhs.y) * (y - rhs.y);
	}

	Point transpose()
	{
		return Point(y, x);
	}

	bool operator==(const Point &rhs) const
	{
		return x == rhs.x && y == rhs.y;
	}

	Point operator-(const Point &rhs)
	{
		auto dx = std::abs(x - rhs.x);
		auto dy = std::abs(y - rhs.y);

		return Point(dx, dy);
	}
};

Point operator-(const Point &lhs, const Point &rhs)
{
	auto dx = std::abs(lhs.x - rhs.x);
	auto dy = std::abs(lhs.y - rhs.y);

	return Point(dx, dy);
}

Point operator+(const Point &lhs, const Point &rhs)
{
	return Point(lhs.x + rhs.x, lhs.y + rhs.y);
}

Point operator*(const Point &lhs, const int &rhs)
{
	return Point(lhs.x * rhs, lhs.y * rhs);
}

namespace std {
	template <>
	struct hash<Point> {
		size_t operator()(const Point& p) const {
			return std::hash<int>{}(p.x) ^ (std::hash<int>{}(p.y) << 1);
		}
	};
}

struct HashSetHash {
	size_t operator()(const std::unordered_set<Point>& s) const {
		size_t h = 0;
		for (const auto& p : s) {
			h ^= std::hash<Point>{}(p) + 0x9e3779b9 + (h << 6) + (h >> 2);
		}
		return h;
	}
};

bool contains(const std::vector<std::unordered_set<Point>> &squares, const Point &tree, const Point &otherTree)
{
	return std::any_of(squares.begin(), squares.end(),
		[&tree, &otherTree] (const std::unordered_set<Point> &square) {
				return square.contains(tree) && square.contains(otherTree);
	});
}

bool contains(const std::vector<std::unordered_set<Point>> &squares, const std::array<Point, 4> &corners)
{
	return std::any_of(squares.begin(), squares.end(),
		[&corners] (const std::unordered_set<Point> &square) {
				return square.contains(corners[0])
						&& square.contains(corners[1])
						&& square.contains(corners[2])
						&& square.contains(corners[3]);
	});
}

bool isSquare(std::array<Point, 4> &corners) {
	std::vector<int> distances = {
		corners[0].dist(corners[1]),
		corners[0].dist(corners[2]),
		corners[0].dist(corners[3]),
		corners[1].dist(corners[2]),
		corners[1].dist(corners[3]),
		corners[2].dist(corners[3]),
	};

	// Sort distances: first 4 are sides, last 2 are diagonals
	std::sort(distances.begin(), distances.end());

	// Check for valid square conditions
	return distances[0] > 0 && // Side length > 0
		   distances[0] == distances[1] && // First two sides equal
		   distances[1] == distances[2] && // Second and third sides equal
		   distances[2] == distances[3] && // Third and fourth sides equal
		   distances[4] == distances[5] && // Diagonals equal
		   distances[4] == 2 * distances[0]; // Diagonal^2 = 2 * Side^2
}

int pt2(const fs::path &path)
{
	if (!fs::exists(path)) {
		std::println("Path: {} does not exist", path);
	}

	std::println("Analysing file: {}", path);
	std::fstream input(path, std::ios::in);

	std::vector<std::string> forest;
	using usp = std::unordered_set<Point>;
	usp treeMap;

	std::vector<std::unordered_set<Point>> squares;

	std::string line;
	int lineNr = 0;
	while (std::getline(input, line)) {
		forest.push_back(line);
		std::println("{}", line);

		for (int i = 0; i < line.length(); i++) {
			if (line[i] == '#') {
				treeMap.insert(Point(i, lineNr));
			}
		}

		++lineNr;
	}

	std::size_t squareCount{};

	for(const auto &tree : treeMap) {
		for(const Point &otherTree : treeMap) {
			if (tree == otherTree) {
				continue;
			}

			Point invertedDiff = (otherTree - tree).transpose();

			for (auto diff : {invertedDiff, invertedDiff * -1})
			{
				auto c2 = tree + diff;
				if (c2.y < 0 || c2.x < 0
					|| c2.y >= forest.size() || c2.x >= forest[0].size()
					|| forest[c2.y][c2.x] != '#')
				{
					continue;
				}

				auto c3 = otherTree + diff;
				if (c3.y < 0 || c3.x < 0
					|| c3.y >= forest.size() || c3.x >= forest[0].size()
					|| forest[c3.y][c3.x] != '#')
				{
					continue;
				}

				std::array<Point, 4> corners{ tree, otherTree, c2, c3 };

				if (!isSquare(corners)) {
					continue;
				}

				if (contains(squares, corners)) {
					continue;
				}

				squares.push_back({corners.begin(),corners.end()});
			}

		}
	}

	std::println("Square count: {}\n", squares.size());

	return 0;
}

int main(int argc, char *argv[])
{
	// pt1();
	// for (size_t i = 15; i < 19; i++) {
	// 	fs::path path("../test" + std::to_string(i));
	// 	pt2(path);
	// }
	fs::path path("../input");
	pt2(path);
}

