#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../../tester.h"

static int64_t press(const char *btn, int64_t v) {
	char s[64];
	snprintf(s, sizeof(s), "%ld", v);

	if (!strcmp(btn, "oct"))
		snprintf(s, sizeof(s), "%lo", v);
	else if (!strcmp(btn, "bksp"))
		s[strlen(s) - 1] = 0;
	else if (btn[0] == '*')
		return v * atol(btn + 1);
	else if (btn[0] == '/')
		return v / atol(btn + 1);
	else if (strstr(btn, "->"))
		for (char *c = s; *c; c++)
			*c = *c == btn[0] ? btn[3] : *c;
	else if (v)
		strcat(s, btn);
	else
		return atol(btn);

	return atol(s);
}

static int read_buttons(const char *filename, char btns[][16]) {
	FILE *input = fopen(filename, "r");
	if (!input)
		return -1;

	int n = 0;
	while (fscanf(input, " [%15[^]]]", btns[n]) == 1)
		n++;
	fclose(input);
	return n;
}

static int64_t solution1(const char *filename) {
	char btns[32][16];
	int n = read_buttons(filename, btns);
	if (n < 0)
		return -1;

	int64_t seen[40000] = {0};
	int count = 1, start = 0;
	for (int presses = 0; presses < 3; presses++) {
		int end = count;
		for (int i = start; i < end; i++) {
			for (int b = 0; b < n; b++) {
				int64_t next = press(btns[b], seen[i]);
				bool known = false;
				for (int k = 0; k < count; k++)
					known |= seen[k] == next;
				if (!known)
					seen[count++] = next;
			}
		}
		start = end;
	}

	int64_t sum = 0;
	for (int i = 0; i < count; i++)
		sum += seen[i];
	return sum;
}

static int64_t solution2(const char *filename) {
	char btns[32][16];
	int n = read_buttons(filename, btns);
	if (n < 0)
		return -1;

	bool visited[10000] = {true};
	int queue[10000] = {0};
	int count = 1;
	int64_t sum = 0;
	for (int i = 0; i < count; i++) {
		sum += queue[i];
		for (int b = 0; b < n; b++) {
			int64_t next = press(btns[b], queue[i]);
			if (next < 10000 && !visited[next]) {
				visited[next] = true;
				queue[count++] = next;
			}
		}
	}
	return sum;
}

int main()
{
	test("solution 1, sample", solution1("sample"), 4268);
	test("solution 1, input", solution1("input"), 21505);

	test("solution 2, sample", solution2("sample"), 35332647);
	test("solution 2, input", solution2("input"), 39105514);
}
