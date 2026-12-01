#include <utils.h>

uint64_t solve(const std::string &input) {
	uint64_t result = 1;

	auto lines = splitInt(input, "\n");
	std::unordered_map<int, int> count{};
	for (const auto id : lines) {
		count.try_emplace(id, 0.0).first->second++;
	}
	auto count_vec = std::vector<int>();
	for (const auto [k, v] : count) {
		count_vec.push_back(v);
	}
	auto max3 = maxN(count_vec, 3);
	for (const auto [k, v] : count) {
		if (std::ranges::find(max3, v) != max3.end()) {
			result *= k;
		}
	}


	return result;
}

int main(int argc, char** argv) {
    auto runner = Runner<uint64_t>(solve, 2026, 1);
    runner.addTestFile("t1.txt", 186276);

    runner.addInputFile("i1.txt");

    runner.run();
}