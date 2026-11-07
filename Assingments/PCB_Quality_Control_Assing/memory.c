#include <stdio.h>
#include <stdlib.h>
#include "memory.h"

void malloc_memory_check(void *pointer){
    if(pointer == NULL){
        printf("Memory format allocation error\n");
        exit(1);
    }
}