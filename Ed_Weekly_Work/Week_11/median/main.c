#include <stdio.h>
#include "median.h"
#include "user_io.h"

int main(void){
	
	char str[MAX_STR_LEN];
	double array[MAX_ARRAY_LEN];
	size_t n = 0;

	printf("Please enter an array of numbers separated by whitespaces: ");
	if(getl(str, sizeof(str)) == NULL || getArrayFromStr(str, array, &n) != 0){
		printf("Invalid input.\n");
		return 0;
	}

	printf("The median is: %.2f\n", medianOfArray(n, array));
	
	return 0;
}
