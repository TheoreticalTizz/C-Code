#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#define MAX_NAME_LEN 50   // longest name is 49 chars + '\0'

// Reads n names from stdin into names
void read_names(char names[][MAX_NAME_LEN], int n);

// Sorts names into alphabetical order
void sort_names(char names[][MAX_NAME_LEN], int n);

// Compare function for qsort: returns <0, 0 or >0 like strcmp
int compare_names(const void *a, const void *b);

// Prints each name on its own line
void print_names(char names[][MAX_NAME_LEN], int n);

#endif
