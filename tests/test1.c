#include <stdio.h>
#include <stdlib.h>
#include "memleak.h"

int main() {
    atexit(print_leaks);

    int *p = malloc(sizeof(int) * 10); // Allocated but NOT free
    char *q = malloc(50);
    free(q);

    printf("Test1 running with intentional leak...\n");
    return 0;
}
