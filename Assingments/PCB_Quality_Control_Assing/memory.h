#ifndef MEMORY_H
#define MEMORY_H

// Memory helpers shared by every module.

// Prints an error and exits the program if pointer is NULL (malloc failed).
void malloc_memory_check(void *pointer);

#endif