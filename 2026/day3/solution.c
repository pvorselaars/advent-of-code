#include <math.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "../../tester.h"

static int read_map(const char *filename, char **map) {
	FILE *input = fopen(filename, "r");
	if (!input)
		return -1;

	fseek(input, 0, SEEK_END);
	long size = ftell(input);
	rewind(input);

	*map = malloc(size + 1);
	if (!*map) {
		fclose(input);
		return -1;
	}

	size_t n = fread(*map, 1, size, input);
	(*map)[n] = '\0';
	fclose(input);

	return size;
}

static int64_t solution1(const char *filename) {
	char *map = NULL;
	const int size = read_map(filename, &map);
	if (size < 0)
		return size;

	int result = 0;
	const int width = strchr(map, '\n') - map;
	for (size_t x = 0; x < width; x++) {
		for (size_t y = 0; y < width; y++) {
			for (size_t s = 1; s < width - x && s < width - y; s++) {
				if (map[x * (width+1) + y] == '#' &&
					map[(x + s) * (width+1) + y] == '#' &&
					map[(x + s) * (width+1) + (y + s)] == '#' &&
					map[x * (width+1) + (y + s)] == '#')
					result++;
			}
		}
	}

	//printf("%s\n", map);
	free(map);

	return result;
}

typedef struct {
	int x;
	int y;
} point;

static bool hash(const int x, const int y, const int width, const char *map) {
	if (x < 0 || y < 0 || x >= width || y >= width) return false;
	return map[x * (width+1) + y] == '#';
}

static int64_t solution2(const char *filename) {
	char *map = NULL;
	const int size = read_map(filename, &map);
	if (size < 0)
		return size;

	int result = 0;
	int k = 0;
	const int width = strchr(map, '\n') - map;
	point *pts = malloc(width*width*sizeof(point));
	for (int x = 0; x < width; x++) {
		for (int y = 0; y < width; y++) {
			if (hash(x, y, width, map))
				pts[k++] = (point){.x = x, .y = y};
		}
	}

	for (int i = 0; i < k; i++) {
		for (int j = i + 1; j < k; j++) {
			int ax = pts[i].x;
			int ay = pts[i].y;
			int bx = pts[j].x;
			int by = pts[j].y;
			int dx = bx - ax;
			int dy = by - ay;
			for (int r = -1; r <= 1; r += 2) {
				int rx = -dy * r;
				int ry = dx * r;

				if (hash(bx + rx, by + ry, width, map) &&
					hash(ax + rx, ay + ry, width, map))
					result++;
			}
		}
	}

	free(map);
	free(pts);

	return result / 4;
}

int main()
{
	test("solution 1, sample 1", solution1("sample1"), 1);
	test("solution 1, sample 2", solution1("sample2"), 1);
	test("solution 1, sample 3", solution1("sample3"), 1);
	test("solution 1, sample 4", solution1("sample4"), 1);
	test("solution 1, sample 5", solution1("sample5"), 2);
	test("solution 1, sample 6", solution1("sample6"), 2);
	test("solution 1, sample 7", solution1("sample7"), 2);
	test("solution 1, sample 8", solution1("sample8"), 2);
	test("solution 1, sample 9", solution1("sample9"), 5);
	test("solution 1, sample 10", solution1("sample10"), 30);

	test("solution 1, input", solution1("input"), 267);

	test("solution 2, sample 11", solution2("sample11"), 1);
	test("solution 2, sample 12", solution2("sample12"), 6);
	test("solution 2, sample 13", solution2("sample13"), 196);

	test("solution 2, input", solution2("input"), 893);
}