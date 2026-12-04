#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../../tester.h"

bool detect_pattern(uint *period, const char *str) {
	const uint len = strlen(str);
	for (uint p = 1; p <= len; p++) {
		char seen[len];
		memset(seen, '?', p);
		bool ok = true;
		for (uint i = 0; i < len; i++) {
			if (str[i] == '?') continue;
			uint r = i % p;
			if (seen[r] == '?') {
				seen[r] = str[i];
			} else if (seen[r] != str[i]) {
				ok = false;
				break;
			}
		}
		if (ok) {
			*period = p;
			return true;
		}
	}
	return false;
}

static int64_t solution1(const char *filename) {
	FILE *input = fopen(filename, "r");
	if (!input)
		return -1;

	char line[256];

	uint result = 0;
	while (fgets(line, sizeof(line), input) != NULL) {
		uint period = 0;
		line[strcspn(line, "\n")] = 0;
		if (detect_pattern(&period, line)) {
			result += period;
		}

	}

	fclose(input);
	return result;
}

static int64_t solution2(const char *filename) {
	FILE *input = fopen(filename, "r");
	if (!input)
		return -1;

	fseek(input, 0, SEEK_END);
	size_t size = ftell(input);
	rewind(input);

	char *buffer = malloc(size + 1);
	size_t len = fread(buffer, 1, size, input);
	buffer[len] = 0;

	uint write = 0;
	for (uint read = 0; read < len; read++) {
		if (buffer[read] != '\n')
			buffer[write++] = buffer[read];
	}
	buffer[write] = 0;

	uint period = 0;
	detect_pattern(&period, buffer);

	fclose(input);
	free(buffer);
	return period;
}

int main()
{
	test("solution 1, sample", solution1("sample"), 16);
	test("solution 1, input", solution1("input"), 8019);

	test("solution 2, sample 2", solution2("sample2"), 16);
	test("solution 2, input", solution2("input"), 1561);
}
