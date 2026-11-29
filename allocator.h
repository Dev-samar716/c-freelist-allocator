#ifndef MY_FUNCTIONS_H
#define MY_FUNCTIONS_H

struct Header {
    size_t size;
    int is_free; // 0 if the memory block is allocated, 1 if it is free to use
    struct Header *next;
    struct Header *prev;
};

void *memory_alloc(size_t size);
void free_memory(void *ptr);
void *memory_realloc(void *ptr, size_t size);

#endif