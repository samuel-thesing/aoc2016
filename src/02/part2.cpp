#include <utils.h>

const char* chars = "roygbv";

int getCharIdx(const char c) {
	switch (c) {
		case 'r': return 0;
		case 'o': return 1;
		case 'y': return 2;
		case 'g': return 3;
		case 'b': return 4;
		case 'v': return 5;
		default: {
			spdlog::error("unknown char in input");
			std::exit(0xDEAD);
		}
	}
}

int solve(const std::string &input) {
	if (input.empty()) return 0;

	std::array<int, 26> charMap{};
	std::ranges::fill(charMap, 0);
	for (const char c : input) {
		charMap[c-'a']++;
	}

	int result = charMap['r'-'a'] ? 6 : 0;
	int prev_idx = 0;
	for (int i = 6; i > 0; --i) {
		const char c = chars[i % 6];
		const auto count = charMap[c-'a'];
		if (!count) continue;
		result += modMath(i - prev_idx, 6) + 6 * (count - 1);
		prev_idx = i;
	}

	return result;
}

int main(int argc, char** argv) {
	auto runner = Runner<int>(solve, 2026, 2);
	runner.addTestString("rybryb", 32);
	runner.addTestString("vrvbvg", 33);
	runner.addTestString("groovyyoyo", 55);
	runner.addTestString("roygbvroygbvroygbv", 103);

	runner.addInputFile("i1.txt");

	runner.run();
}