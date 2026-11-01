#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <limits.h>

#include "bitmap.h"

// Converts str to a long in *value. Returns 1 if str is a whole number, 0 otherwise.
static int parse_long(const char *str, long *value) {
    char *end;
    errno = 0;
    *value = strtol(str, &end, 10);
    return end != str && *end == '\0' && errno == 0;
}

int main(int argc, char **argv) {

    if (argc != 4) {
        fprintf(stderr, "Usage: %s <image_filename> <X> <Y>\n", argv[0]);
        return 1;
    }

    long x, y;
    if (!parse_long(argv[2], &x) || !parse_long(argv[3], &y)) {
        printf("Invalid pixel coordinates\n");
        return 0;
    }

    Bmp bmp = read_bmp(argv[1]);

    if (x < 0 || y < 0 || x >= (long)bmp.width || y >= (long)bmp.height) {
        printf("Invalid pixel coordinates\n");
    } else {
        // Rows (y) come first, then columns (x); row 0 is the bottom of the image
        unsigned char *pixel = bmp.pixels[y][x];
        printf("Pixel (X=%ld, Y=%ld): R: %d G: %d B: %d\n",
               x, y, pixel[RED], pixel[GREEN], pixel[BLUE]);
    }

    free_bmp(bmp);
    return 0;
}
