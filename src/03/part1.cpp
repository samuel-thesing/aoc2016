#include <utils.h>

int solve(const std::string &input) {
	int result = 0;

	auto lines = split(input, "\n");
	const auto h = lines.size();
	const auto w = lines[0].size();

    for (int y = 0; y < h; y++) {
    	for (int x = 0; x < w; x++) {
    		if (lines[y][x] != '#') continue;

    		for (int i = 1; i <= min(w-x-1, h-y-1); i++) {
				if (lines[y+i][x] == '#' && lines[y][x+i] == '#' && lines[y+i][x+i] == '#') result++;
    		}
    	}
    }

	return result;
}

int main(int argc, char** argv) {
    auto runner = Runner<int>(solve, 2026, 3);
    runner.addTestFile("t1.txt", 1);
    runner.addTestFile("t2.txt", 1);
    runner.addTestFile("t3.txt", 2);
    runner.addTestFile("t4.txt", 30);

    runner.addInputFile("i1.txt");

    runner.run();
}