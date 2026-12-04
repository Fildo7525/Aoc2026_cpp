#include "Day4.h"
#include <cassert>
#include <cstddef>
#include <filesystem>
#include <print>
#include <set>
#include <string>

namespace fs = std::filesystem;

const std::string_view colors{"roygbv"};

bool matches(const std::string &pattern, const std::string &match, std::string &assignedChars)
{
	if (pattern == match) {
		return true;
	}

	std::set<char> patternLetters(pattern.begin(), pattern.end());
	std::set<char> matchLetters(match.begin(), match.end());
	if (!patternLetters.contains('?') && !matchLetters.contains('?')) {
		return false;
	}

	if (assignedChars.empty()) {
		assignedChars = std::string(pattern.size(), ' ');
	}

	for (size_t i = 0; i < pattern.size(); i++) {
		if (pattern[i] == match[i]) {
			if (assignedChars[i] == ' ') {
				if (match[i] == '?') {
					continue;
				}

				assignedChars[i] = pattern[i];
			}

			continue;
		}

		if (match[i] == '?') {
			if (assignedChars[i] == ' ') {
				assignedChars[i] = pattern[i];
			}
			continue;
		}

		if (pattern[i] != '?') {
			return false;
		}

		if (assignedChars[i] == ' ') {
			assignedChars[i] = match[i];
			continue;
		}

		if (assignedChars[i] != match[i]) {
			return false;
		}
	}

	return true;
}

int process_code(const std::string &code)
{
	using namespace std::string_literals;
	std::set<char> chars(code.begin(), code.end());
	if (chars.size() == 1 || (chars.size() == 2 && chars.contains('?'))) {
		return 1;
	}

	std::string::size_type patternLength = 1;
	while (true) {
		auto pattern = code.substr(0, patternLength);
		std::string assignedChars{};
		auto startIdx = patternLength;

		bool stop = false;
		std::string match;
		while (!stop) {
			if (startIdx + patternLength > code.length()) {
				match = code.substr(startIdx);
				auto subPattern = pattern.substr(0, match.size());

				if (matches(subPattern, match, assignedChars)) {
					return patternLength;
				}

				break;
			}
			else {
				match = code.substr(startIdx, patternLength);
			}

			std::println("Pattern {} match {}", pattern, match);

			assert(pattern.size() == match.size());

			if (!matches(pattern, match, assignedChars)) {
				break;
			}

			startIdx = startIdx + patternLength;
		}

		++patternLength;

		if (patternLength == code.size()) {
			return patternLength;
		}
	}
}

int pt1(const fs::path &path)
{
	std::fstream input(path, std::ios::in);
	std::string code;

	std::size_t numOfInstructions{0};

	while (std::getline(input, code)) {
		std::println("Code: {}", code);

		auto tmp =  process_code(code);
		numOfInstructions += tmp;

		std::println("Intermediate code size: {}\n", tmp);
	}

	std::println("Total number of instructions: {}\n", numOfInstructions);

	return numOfInstructions;
}

int pt2(const fs::path &path)
{
	std::fstream input(path, std::ios::in);
	std::string code = "";

	std::size_t numOfInstructions{0};

	std::string line;
	while (std::getline(input, line)) {
		code = code + line;
	}

	std::println("{}", code);

	auto tmp =  process_code(code);
	numOfInstructions += tmp;

	std::println("Total number of instructions: {}\n", numOfInstructions);

	return numOfInstructions;
}

int main(int argc, char *argv[])
{
	// pt1("../input");
	pt2("../input");
}

