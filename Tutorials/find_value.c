/**
 * Tutorial Activity 2: corrected find_value
 */

#include <stdio.h>

#define MAPSIZEX 4
#define MAPSIZEY 4

// find_value: searches map for the first cell equal to value.
// Returns 1 if found (and writes the column/row into *found_ix/*found_iy),
// or 0 if not found (outputs are left unchanged).
int find_value(int map[MAPSIZEY][MAPSIZEX], int value,
               int *found_ix, int *found_iy) {
    for (int iy = 0; iy < MAPSIZEY; iy++) {
        for (int ix = 0; ix < MAPSIZEX; ix++) {
            if (map[iy][ix] == value) {
                *found_ix = ix;
                *found_iy = iy;
                return 1;   // stop at the first match
            }
        }
    }
    return 0;
}

int main(void) {

    int map[MAPSIZEY][MAPSIZEX] = {
        { 1,  2,  3,  4},
        { 5,  6,  7,  8},
        { 9, 10,  7, 12},
        {13, 14, 15, 16}
    };

    int ix, iy;
    int tests[] = {7, 1, 16, 99};

    for (int i = 0; i < 4; i++) {
        if (find_value(map, tests[i], &ix, &iy)) {
            printf("%d found at row %d, column %d\n", tests[i], iy, ix);
        } else {
            printf("%d not found\n", tests[i]);
        }
    }

    return 0;
}
