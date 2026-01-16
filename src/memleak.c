#include "memleak.h"
#include <stdio.h>

/* 
   VERY IMPORTANT:
   Disable malloc/free macros inside this file.
   Otherwise my_malloc() would call itself recursively.
*/
#undef malloc
#undef free

// Structure to track each allocation
typedef struct MemEntry {
    void *ptr;
    size_t size;
    const char *file;
    int line;
    struct MemEntry *next;
} MemEntry;

// Head of linked list 
static MemEntry *head = NULL;

// Add a new allocation entry 
static void add_entry(void *ptr, size_t size, const char *file, int line) {
    MemEntry *entry = (MemEntry *)malloc(sizeof(MemEntry));
    if (!entry) return;

    entry->ptr  = ptr;
    entry->size = size;
    entry->file = file;
    entry->line = line;
    entry->next = head;
    head = entry;
}

// remove allocation entry when free is called
static void remove_entry(void *ptr) {
    MemEntry **curr = &head;

    while (*curr) {
        if ((*curr)->ptr == ptr) {
            MemEntry *tmp = *curr;
            *curr = tmp->next;
            free(tmp);
            return;
        }
        curr = &((*curr)->next);
    }
}

//custom malloc 
void *my_malloc(size_t size, const char *file, int line) {
    void *ptr = malloc(size);   // real malloc
    if (ptr) {
        add_entry(ptr, size, file, line);
    }
    return ptr;
}

//custom free 
void my_free(void *ptr, const char *file, int line) {
    (void)file;   // unused (reserved for future use)
    (void)line;

    if (!ptr) return;

    remove_entry(ptr);
    free(ptr);   
}

// print
void print_leaks(void) {
    MemEntry *curr = head;
    size_t total_bytes = 0;
    int leak_count = 0;

    if (!curr) {
        printf("No memory leaks detected.\n");
        return;
    }

    printf("\n MEMORY LEAK REPORT\n");
    printf("====================\n");

    while (curr) {
        printf(
            "Leak #%d: %zu bytes | Address: %p | Location: %s:%d\n",
            ++leak_count,
            curr->size,
            curr->ptr,
            curr->file,
            curr->line
        );
        total_bytes += curr->size;
        curr = curr->next;
    }

    printf("--------------------\n");
    printf("Total leaks   : %d\n", leak_count);
    printf("Total bytes  : %zu\n", total_bytes);
    printf("====================\n");
}
