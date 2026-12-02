#include <utils.h>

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
	int result = 0;

	// r o y g b v
	int prev_idx = 0;
    for (const char i : input) {
		const int idx = getCharIdx(i);
    	if (idx == prev_idx) {
    		result += 6;
    	} else {
    		result += (idx - prev_idx + 6) % 6;
    	}
    	prev_idx = idx;
    }

	return result;
}

int main(int argc, char** argv) {
    auto runner = Runner<int>(solve, 2026, 2);
    runner.addTestString("obbvb", 16);
	runner.addTestString("roygbv", 11);
	runner.addTestString("vbgyor", 30);
	runner.addTestString("vvvvvv", 35);

    runner.addInputFile("i1.txt");

    runner.run();
}