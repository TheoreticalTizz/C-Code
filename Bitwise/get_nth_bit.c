/**
 * C program to get the nth bit of a number
 */

#include <stdio.h>

int main(void) {

    int num, n;

    // read in the number and which bit to check
    printf("Input number: ");
    if (scanf("%d", &num) != 1) {
        printf("Invalid number.\n");
        return 1;
    }

    printf("Input nth bit number: ");
    if (scanf("%d", &n) != 1 || n < 0 || n > 31) {
        printf("Bit must be between 0 and 31.\n");
        return 1;
    }

    // shift bit n down to position 0, then mask off everything else
    // (cast to unsigned so >> never drags in sign bits)
    int bit = ((unsigned int)num >> n) & 1;

    if (bit) {
        printf("%d bit of %d is set (1).\n", n, num);
    } else {
        printf("%d bit of %d is not set (0).\n", n, num);
    }

    return 0;
}
