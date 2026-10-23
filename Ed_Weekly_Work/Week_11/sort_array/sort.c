#include "sort.h"
#include <stddef.h>

// Bubble sort using pointers: each pass walks p along the array and swaps
// neighbours that are out of order. After a pass the largest remaining value
// has "bubbled" to the end, so the next pass can stop one element earlier.
// Stops as soon as a pass makes no swaps (array is sorted).
void sorting(int *array, int len){
	if (array == NULL || len < 2) {
		return;
	}

	int *end = array + len - 1;   // last element still to be sorted
	int swapped = 1;

	while (swapped) {
		swapped = 0;
		for (int *p = array; p < end; p++) {
			if (*p > *(p + 1)) {
				int tmp = *p;
				*p = *(p + 1);
				*(p + 1) = tmp;
				swapped = 1;
			}
		}
		end--;
	}
}
