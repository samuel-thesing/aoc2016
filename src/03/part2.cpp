#include <utils.h>

int solve(const std::string &input) {
	int result = 0;

	auto lines = split(input, "\n");
	const int h = lines.size();
	const int w = lines[0].size();

	for (int y = 0; y < h; y++) {
		for (int x = 0; x < w; x++) {
			if (lines[y][x] != '#') continue;

			const auto minRight = min(w-x-1, h-y-1);
			for (int i = 1; i <= minRight; i++) {
				const auto minLeft = min(x, h-i-y-1);
				for (int j = 0; j <= minLeft; j++) {
					if (lines[y+j][x+i] != '#') continue;
					if (lines[y+i+j][x+i-j] != '#') continue;
					if (lines[y+i][x-j] != '#') continue;
					result++;
				}
			}
		}
	}

	return result;
}

int main(int argc, char** argv) {
	auto runner = Runner<int>(solve, 2026, 3);
	runner.addTestFile("t5.txt", 1);
	runner.addTestFile("t6.txt", 1);
	runner.addTestFile("t7.txt", 6);
	runner.addTestFile("t8.txt", 196);

	runner.addInputFile("i1.txt");

	runner.run();
}