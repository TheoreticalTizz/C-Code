/**
 * C program to find highest order set bit in a number
 */

#include <stdio.h>
#define INT_SIZE sizeof(int) * 8 //Integer size in bits

int main(void) {

    int num;

    // read in the number
    printf("Input any number: ");
    if (scanf("%d", &num) != 1) {
        printf("Invalid number.\n");
        return 1;
    }

    // walk from the top bit down; the first set bit we hit is the highest
    int order = -1;
    for (int i = INT_SIZE - 1; i >= 0; i--) {
        if (((unsigned int)num >> i) & 1) {
            order = i;
            break;
        }
    }

    if (order == -1) {
        printf("%d has no set bits.\n", num);
    } else {
        printf("Highest order set bit in %d is %d.\n", num, order);
    }

    return 0;
}
