/**
 * C program to find highest order set bit in a number
 */

#include <stdio.h>
#define INT_SIZE sizeof(int) * 8 //Integer size in bits

int main(void) {

    int num;
    int order = -1; // stays -1 if no bit is set (num == 0)

    printf("Input any number: ");
    scanf("%d", &num);

    // walk from the top bit down; the first set bit we hit is the highest
    for (int i = INT_SIZE - 1; i >= 0; i--) {
        if (((unsigned int)num >> i) & 1) {
            order = i;
            break;
        }
    }

    printf("Highest order set bit in %d is %d.\n", num, order);

    return 0;
}
