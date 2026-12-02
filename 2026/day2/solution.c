#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "../../tester.h"

static uint32_t calculate_path(char *program) {
	char *path = "roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv";
	char *p = path+1;
	uint32_t result = 0;
	while (*program != 0) {
		while (true) {
			if (*p == 0)
				p = path;

			result++;
			if (*p++ == *program)
				break;
		}
		program++;
	}
	return result;
}

static bool read_program(const char *filename, char **program) {
	size_t cap = 0;

	FILE *input = fopen(filename, "r");
	if (!input)
		return false;

	ssize_t len = getline(program, &cap, input);
	fclose(input);
	if (len < 0)
		return false;

	return true;
}

static uint64_t solution1(const char *filename) {
	char *program = NULL;
	if (!read_program(filename, &program))
		return -1;

	return calculate_path(program);
}

static uint32_t to_index(const char color) {
	if (color == 'r')
		return 0;

	if (color == 'o')
		return 1;

	if (color == 'y')
		return 2;

	if (color == 'g')
		return 3;

	if (color == 'b')
		return 4;

	if (color == 'v')
		return 5;
}

static char to_instruction(const uint32_t idx) {
	switch (idx) {
		case 0:
			return 'r';
		case 1:
			return 'o';
		case 2:
			return 'y';
		case 3:
			return 'g';
		case 4:
			return 'b';
		case 5:
			return 'v';
		default:
			return 'x';
	}
}

static char pick_color(uint32_t *hist, uint32_t *step) {
	while (*step < 6 && hist[(6 - *step) % 6] == 0)
		(*step)++;

	if (*step >= 6)
		return 'x';

	const uint32_t c = (6 - *step) % 6;
	hist[c]--;
	return to_instruction(c);
}

static uint64_t solution2(const char *filename) {
	char *program = NULL;
	if (!read_program(filename, &program))
		return -1;

	uint32_t hist[6] = {0};
	const size_t len = strlen(program);
	for (size_t i = 0; i < len; i++)
		hist[to_index(program[i])]++;

	uint32_t step = 0;
	for (size_t i = 0; i < len; i++)
		program[i] = pick_color(hist, &step);

	const uint32_t result = calculate_path(program);
	free(program);
	return result;
}

int main()
{
	test("solution 1, sample 1", solution1("sample1"), 16);
	test("solution 1, sample 2", solution1("sample2"), 11);
	test("solution 1, sample 3", solution1("sample3"), 30);
	test("solution 1, sample 4", solution1("sample4"), 35);
	test("solution 1, input", solution1("input"), 3714);

	test("solution 2, sample 5", solution2("sample5"), 33);
	test("solution 2, sample 6", solution2("sample6"), 55);
	test("solution 2, sample 7", solution2("sample7"), 103);
	test("solution 2, input", solution2("input"), 6097);
}