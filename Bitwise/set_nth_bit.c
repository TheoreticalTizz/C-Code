/**
 * C program to set the nth bit of a number
 */

#include <stdio.h>

int main(void) {

    int num, n;

    // read in the number and which bit to set
    printf("Enter any number: ");
    if (scanf("%d", &num) != 1) {
        printf("Invalid number.\n");
        return 1;
    }

    printf("Enter nth bit to set (0-31): ");
    if (scanf("%d", &n) != 1 || n < 0 || n > 31) {
        printf("Bit must be between 0 and 31.\n");
        return 1;
    }

    // set bit n: build a mask with only bit n on, then OR it in
    // (1u so that 1 << 31 doesn't overflow a signed int)
    int result = num | (1u << n);

    printf("Bit set successfully.\n\n");
    printf("Number before setting %d bit: %d (in decimal)\n", n, num);
    printf("Number after setting %d bit: %d (in decimal)\n", n, result);

    return 0;
}
