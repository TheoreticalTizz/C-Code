#include "sort.h"

// Bubble sort using pointers: each pass walks cur along the array and swaps
// neighbours that are out of order. After a pass the largest remaining value
// has "bubbled" to the end, so the next pass can stop one element earlier.
// Stops as soon as a pass makes no swaps (array is sorted).
void sorting(int *p,int len) {
	if (len < 2) {
		return;
	}

	int *end = p + len - 1;   // last element still to be sorted
	int swapped = 1;

	while (swapped) {
		swapped = 0;
		for (int *cur = p; cur < end; cur++) {
			if (*cur > *(cur + 1)) {
				int tmp = *cur;
				*cur = *(cur + 1);
				*(cur + 1) = tmp;
				swapped = 1;
			}
		}
		end--;
	}
}
