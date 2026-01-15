#include <stdio.h>
#include <stdlib.h>
#include "memleak.h"

int main() {
    atexit(print_leaks);

    int *p = malloc(sizeof(int) * 10);
    char *q = malloc(50);

    free(p);
    free(q);

    printf("Test2 running with all memory freed...\n");
    return 0;
}
