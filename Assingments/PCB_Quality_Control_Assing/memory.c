#include <stdio.h>
#include <stdlib.h>
#include "memory.h"

// Prints an error and exits the program if pointer is NULL (malloc failed).
void malloc_memory_check(void *pointer){
    if(pointer == NULL){
        fprintf(stderr,"Memory allocation failed\n");
        exit(1);
    }
}

