#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

#include "../../tester.h"

bool histogram(const char *filename, uint32_t *hist) {
	FILE *input = fopen(filename, "r");
	if (!input)
		return false;

	char line[32];

	while (fgets(line, sizeof(line), input)) {
		const uint64_t id = strtoul(line, NULL, 10);
		if (id > 1024)
			return false;
		hist[id] += 1;
	}
    fclose(input);
	return true;
}

static uint64_t solution1(const char *filename) {
	uint32_t hist[1024] = {0};
	if (!histogram(filename, hist))
		return 0;

	uint32_t result = 1;
    for (size_t j = 0; j < 3; j++) {
        uint32_t best = 0;
        for (size_t i = 1; i < 1024; i++)
            if (hist[i] > hist[best])
                best = i;

    	hist[best] = 0;
    	result *= best;
    }

	return result;
}

static uint64_t solution2(const char *filename) {
	uint32_t hist[1024] = {0};
	if (!histogram(filename, hist))
		return 0;

	uint32_t result = 1;
	hist[0] = UINT32_MAX;
	for (size_t j = 0; j < 3; j++) {
		uint32_t best = 0;
		for (size_t i = 1; i < 1024; i++)
			if (hist[i] > 0 && hist[i] < hist[best])
				best = i;

		hist[best] = 0;
		result *= best;
	}

	return result;
}

int main(int argc, char *argv[])
{
	test("solution 1, sample", solution1("sample"), 186276);
	test("solution 1, input", solution1("input"), 112105312);
	test("solution 2, sample", solution2("sample"), 193050);
	test("solution 2, input", solution2("input"), 142554384);
}