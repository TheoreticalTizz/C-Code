#include <stdio.h>
#include "sort.h"

int main(void){
	
	int array[] = {3, 9, 1, 7, 5};
	
	int len = sizeof(array)/sizeof(int);
	
	// Call sorting function here.
	sorting(array,len);
	for (size_t i = 0; i < len; ++i) {
		printf("%d ", array[i]);
	}
	printf("\n");
	
  	return 0;
}
