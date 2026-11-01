#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <errno.h>

#include "bitmap.h"

// A pixel location waiting on the search stack
typedef struct {
    long x;
    long y;
} Point;

// Converts str to a long in *value. Returns 1 if str is a whole number, 0 otherwise.
static int parse_long(const char *str, long *value) {
    char *end;
    errno = 0;
    *value = strtol(str, &end, 10);
    return end != str && *end == '\0' && errno == 0;
}

// Returns true if two pixels have the same R, G and B values
static bool same_colour(const unsigned char *a, const unsigned char *b) {
    return a[RED] == b[RED] && a[GREEN] == b[GREEN] && a[BLUE] == b[BLUE];
}

// Depth-first flood fill from (x, y). Reads colours from "original" and paints
// the matching connected region in "filled". Returns the number of pixels filled.
// Uses its own stack instead of recursion, so large regions can't overflow the call stack.
static long flood_fill(Bmp original, Bmp filled, long x, long y, const unsigned char fill[3]) {
    long width = (long)original.width;
    long height = (long)original.height;
    const unsigned char *target = original.pixels[y][x];

    // visited[row * width + col] stops a pixel being pushed twice. Comparing
    // against "original" (not "filled") means it works even if the fill colour
    // is the same as the region's colour.
    bool *visited = calloc((size_t)width * height, sizeof(bool));
    Point *stack = malloc((size_t)width * height * sizeof(Point));
    if (visited == NULL || stack == NULL) {
        fprintf(stderr, "Out of memory\n");
        exit(1);
    }

    const long dx[4] = {0, 0, -1, 1};   // up, down, left, right
    const long dy[4] = {1, -1, 0, 0};

    long top = 0;
    long count = 0;
    stack[top++] = (Point){x, y};
    visited[y * width + x] = true;

    while (top > 0) {
        Point p = stack[--top];

        unsigned char *pixel = filled.pixels[p.y][p.x];
        pixel[RED] = fill[RED];
        pixel[GREEN] = fill[GREEN];
        pixel[BLUE] = fill[BLUE];
        count++;

        for (int i = 0; i < 4; i++) {
            long nx = p.x + dx[i];
            long ny = p.y + dy[i];
            if (nx < 0 || ny < 0 || nx >= width || ny >= height) {
                continue;
            }
            if (!visited[ny * width + nx] && same_colour(original.pixels[ny][nx], target)) {
                visited[ny * width + nx] = true;
                stack[top++] = (Point){nx, ny};
            }
        }
    }

    free(stack);
    free(visited);
    return count;
}

int main(int argc, char **argv) {

    if (argc != 8) {
        fprintf(stderr, "Usage: %s <image_input> <X> <Y> <R> <G> <B> <image_output>\n", argv[0]);
        return 1;
    }

    long x, y;
    if (!parse_long(argv[2], &x) || !parse_long(argv[3], &y)) {
        printf("Invalid pixel coordinates\n");
        return 0;
    }

    long rgb[3];
    for (int c = 0; c < 3; c++) {
        if (!parse_long(argv[4 + c], &rgb[c]) || rgb[c] < 0 || rgb[c] > 255) {
            fprintf(stderr, "Invalid colour: R, G and B must be 0-255\n");
            return 1;
        }
    }
    const unsigned char fill[3] = {(unsigned char)rgb[0], (unsigned char)rgb[1], (unsigned char)rgb[2]};

    Bmp original = read_bmp(argv[1]);

    if (x < 0 || y < 0 || x >= (long)original.width || y >= (long)original.height) {
        printf("Invalid pixel coordinates\n");
        free_bmp(original);
        return 0;
    }

    Bmp filled = copy_bmp(original);
    long count = flood_fill(original, filled, x, y, fill);

    write_bmp(filled, argv[7]);
    printf("Flood filled %ld pixels\n", count);

    free_bmp(filled);
    free_bmp(original);
    return 0;
}
