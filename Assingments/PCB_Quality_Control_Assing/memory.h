#ifndef MEMORY_H
#define MEMORY_H


// Memory allocation helper shared by every module.
// Exit with an error if pointer is NULL (malloc failed).
void malloc_memory_check(void *pointer);

#endif