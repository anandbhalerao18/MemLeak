#ifndef MEMLEAK_H
#define MEMLEAK_H

#include <stdlib.h>

void* my_malloc(size_t size, const char* file, int line);
void my_free(void* ptr, const char* file, int line);
void print_leaks(void);

#define malloc(size) my_malloc(size, __FILE__, __LINE__)
#define free(ptr) my_free(ptr, __FILE__, __LINE__)

#endif // MEMLEAK_H
