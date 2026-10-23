#include <stdio.h>
#include <stdlib.h>   // qsort
#include <string.h>   // strcmp, strcpy
#include <ctype.h>    // tolower
#include "functions.h"


// Reads n names from stdin into names
void read_names(char names[][MAX_NAME_LEN], int n){
    for(int i = 0; i < n; i++){
        scanf("%49s", names[i]);
    }
}

// Sorts names into alphabetical order
void sort_names(char names[][MAX_NAME_LEN], int n){
	int swapped = 1;

	while (swapped) {
		swapped = 0;
		for (int i = 0; i < n - 1; i++) {
			if(compare_names(names[i], names[i+1]) > 0) {
				char hold[MAX_NAME_LEN];
				strcpy(hold, names[i]);
				strcpy(names[i], names[i+1]);
				strcpy(names[i+1], hold);
				swapped = 1;
			}
		}
	}
}

// Compare function for qsort: returns <0, 0 or >0 like strcmp, ignoring case
int compare_names(const void *a, const void *b){
	const char *name1 = (const char *)a;
	const char *name2 = (const char *)b;
	int j;

	for(j = 0; name1[j] != '\0' && name2[j] != '\0'; j++){
		int letter1 = tolower((unsigned char)name1[j]);
		int letter2 = tolower((unsigned char)name2[j]);
		if(letter1 > letter2){
			return 1;
		}
		else if(letter1 < letter2){
			return -1;
		}
	}
	// One name has ended: the shorter one ("Ann") comes first, 0 if equal
	return tolower((unsigned char)name1[j]) - tolower((unsigned char)name2[j]);
}

// Prints each name on its own line
void print_names(char names[][MAX_NAME_LEN], int n){
    printf("Sorted strings are: \n");
    for(int i = 0; i < n; i++){
        printf("%s\n", names[i]);
    }
}
