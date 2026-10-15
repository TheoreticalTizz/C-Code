/**
 * C program to check even or odd number using bitwise operator
 */

#include <stdio.h>

int main(void) {

    int num;

    // read in the number
    printf("Enter any number: ");
    if (scanf("%d", &num) != 1) {
        printf("Invalid number.\n");
        return 1;
    }

    // check the LSB (bit 0): 1 means odd, 0 means even
    if (num & 1) {
        printf("%d is odd.\n", num);
    } else {
        printf("%d is even.\n", num);
    }

    return 0;
}
