/**
 @file median.c
 @brief This file contains functions dealing with the calculation of the median of an array
 @author Placeholder
 @date xx/xx/xxxx
 */

#include <stdlib.h>
#include "median.h"

/**
 @brief Compare function for qsort: orders doubles from smallest to largest
 @param a Pointer to the first double
 @param b Pointer to the second double
 @retval -1, 0 or 1 if *a is less than, equal to or greater than *b
 @note Returns a comparison rather than *a - *b, since converting a small double difference to int would round it to 0.
 */
static int compareDoubles(const void *a, const void *b){
	double x = *(const double *)a;
	double y = *(const double *)b;
	return (x > y) - (x < y);
}

/**
 @brief This function takes in a double array "array", and number of elements "n", then sorts elements from smallest to highest while saving it to array
 @param n Number of elements to consider
 @param array The input array, and the array to save the sorted array into
 @note This is an internal function of median.c, hence why the declaration is in median.c rather than median.h. It is hidden from the rest of the program as it may not be designed to be used outside of this file.
 */
static void sortArray(size_t n, double array[]){

	qsort(array, n, sizeof(array[0]), compareDoubles);
	
}

/*	********************************************************************************
	********************************************************************************
	******************************************************************************** */

double medianOfArray(size_t n, double array[]){
	sortArray(n, array);
	
	if(n % 2 == 1){
		return array[n / 2];
	}
	return (array[n / 2 - 1] + array[n / 2]) / 2.0;

}
