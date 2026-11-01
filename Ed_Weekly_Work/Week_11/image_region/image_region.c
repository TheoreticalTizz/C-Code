#include <stdio.h>
#include <stdlib.h>
#include <errno.h>

#include "bitmap.h"

// Converts str to a long in *value. Returns 1 if str is a whole number, 0 otherwise.
static int parse_long(const char *str, long *value) {
    char *end;
    errno = 0;
    *value = strtol(str, &end, 10);
    return end != str && *end == '\0' && errno == 0;
}

int main(int argc, char **argv) {

    if (argc != 6) {
        fprintf(stderr, "Usage: %s <image_filename> <X> <Y> <W> <H>\n", argv[0]);
        return 1;
    }

    long x, y, w, h;
    if (!parse_long(argv[2], &x) || !parse_long(argv[3], &y) ||
        !parse_long(argv[4], &w) || !parse_long(argv[5], &h)) {
        printf("Invalid pixel coordinates\n");
        return 0;
    }

    Bmp bmp = read_bmp(argv[1]);
    long width = (long)bmp.width;
    long height = (long)bmp.height;

    // Box must start inside the image, contain at least one pixel, and not run
    // off the right or top edge (written as w <= width - x so x + w can't overflow)
    if (x < 0 || y < 0 || x >= width || y >= height ||
        w < 1 || h < 1 || w > width - x || h > height - y) {
        printf("Invalid pixel coordinates\n");
        free_bmp(bmp);
        return 0;
    }

    int max[3] = {0, 0, 0};
    unsigned long sum[3] = {0, 0, 0};

    for (long row = y; row < y + h; row++) {
        for (long col = x; col < x + w; col++) {
            unsigned char *pixel = bmp.pixels[row][col];
            for (int c = RED; c <= BLUE; c++) {
                if (pixel[c] > max[c]) {
                    max[c] = pixel[c];
                }
                sum[c] += pixel[c];
            }
        }
    }

    // Integer division truncates, which is what the task asks for
    unsigned long count = (unsigned long)w * (unsigned long)h;

    printf("Maximum Red: %d\n", max[RED]);
    printf("Maximum Green: %d\n", max[GREEN]);
    printf("Maximum Blue: %d\n", max[BLUE]);
    printf("Average RGB: R: %lu G: %lu B: %lu\n",
           sum[RED] / count, sum[GREEN] / count, sum[BLUE] / count);

    free_bmp(bmp);
    return 0;
}
