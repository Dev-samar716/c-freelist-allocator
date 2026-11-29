#include <stdio.h>
#include <windows.h>
#include "allocator.h"

struct Header *free_list_head = NULL;

void heap_init()
{
    int total_size = 2 * 1024 * 1024; // 2 MB

    void *raw_memory = VirtualAlloc(
        NULL,
        total_size,
        MEM_COMMIT | MEM_RESERVE,
        PAGE_READWRITE
     );

     if(raw_memory == NULL) {
         fprintf(stderr, "VirtualAlloc failed: %lu\n", GetLastError());
         return;
     }

    struct Header *current = (struct Header *)raw_memory; // Type casting the raw chunk of memory to a Header pointer
    
    // Filling data in the header
    current->size = total_size;
    current->is_free = 1;
    current->next = NULL;
    current->prev = NULL;

    free_list_head = current; // Setting the head of the free list to the first block
}

struct Header *find_memory(size_t size)
{
   struct Header *current = free_list_head;

   while(current) {
    if(current->is_free == 1 && current->size >= size + sizeof(struct Header)) {
        return current;
    } 
    current = current->next;
   }
   return NULL; // No suitable block found
}

void split_memory(struct Header *block, size_t size) 
{
    //Forming a new block by carving the original block
      struct Header *new_block = (struct Header *)((char *)block + sizeof(struct Header) + size);
      new_block->is_free = 1;
      new_block->size = (block->size - size) - (sizeof(struct Header));
      new_block->next = block->next;
      new_block->prev = block;

      // reconfiguring the original block
      block->next = new_block;
      block->size = size + (sizeof(struct Header));
      block->is_free = 0;
}

void *memory_alloc(size_t size)
{
    // checking if memory chunk is there
    if(free_list_head == NULL) {
        heap_init();
    }

    // finding the suitable block of memory 
    struct Header *temp = find_memory(size);

    if(temp == NULL) {
        printf("Failed to find a suitable block!");
        return NULL;
    }

    struct Header *block = temp;
    
    // Splitting the block in case it exceeds the thereshold
    if(block->size > size + sizeof(struct Header)) {
        split_memory(block, size);
    } else {
        block->is_free = 0;
    }

    return (void *)((char *)block + sizeof(struct Header));
}

void free_memory(void *ptr)
{
    // Guarding the NULL condition
    if(ptr == NULL) {
        return;
    }

    // Falling back to the header
    struct Header *header = (struct Header*)((char*)ptr - sizeof(struct Header));

    // reconfiguring the header
    header->is_free = 1;

    // forward coalensing 
    while (header->next != NULL && header->next->is_free == 1) {
    header->size += header->next->size;
    header->next = header->next->next;

    // Update the prev pointer of the next block if it exists
    if (header->next != NULL) {
        header->next->prev = header;
    }
   }

    // backward coalensing
    while (header->prev != NULL && header->prev->is_free == 1) {
    header->size += header->prev->size;
    header->prev = header->prev->prev;

    // Update the next pointer of the previous block if it exists
    if(header->prev != NULL) {
        header->prev->next = header;
    }
   }
}

void *memory_realloc(void *ptr, size_t size)
{    
    // Moving back to the header from payload
    struct Header *block = (struct Header *)((char *)ptr - sizeof(struct Header));
    
    //For expansion 

    //Checking if the block is already sufficient
    if(block->size >= size + sizeof(struct Header)) {
        return ptr;
    }

    // Coalensing with the next block if the current block is not sufficient
    // Checking if coalensing is possible
    if(block->next != NULL && block->next->is_free == 1 && block->next->size + block->size >= size + sizeof(struct Header)) {
        block->size += block->next->size;
        block->next->is_free = 0;
        block->next = block->next->next;
        return ptr;
    }
  
    if(block->size - size - sizeof(struct Header) >= sizeof(struct Header)) {
       split_memory(block, size); // splitting the extra memory to create a new block
       return ptr;
    }
}