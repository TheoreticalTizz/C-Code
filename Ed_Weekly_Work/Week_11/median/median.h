/**
 @file median.h
 @brief Functions dealing with the calculation of the median of an array
 */

#ifndef MEDIAN_H
#define MEDIAN_H

#include <stddef.h>

/**
 @brief Sorts "array" in place, then returns the median of its first n elements
 @param n Number of elements in the array (must be at least 1)
 @param array The input array (it is left sorted)
 @retval The median: the middle element, or the mean of the two middle elements if n is even
 */
double medianOfArray(size_t n, double array[]);

#endif
