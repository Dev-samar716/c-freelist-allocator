#include <stdio.h>
#include <string.h>
#include "allocator.h"

int main() {
    printf("=== Starting Custom Win32 Allocator Test ===\n\n-");

    // 1. Initialize the heap using VirtualAlloc
    if (heap_init() != 0) {
        printf("Failed to initialize heap!\n");
        return 1;
    }
    printf("[+] Heap initialized successfully.\n\n");

    // 2. Test Allocation 1
    printf("Allocating Block 1 (64 bytes payload)...\n");
    char *block1 = (char *)memory_alloc(64);
    if (block1 == NULL) {
        printf("Allocation 1 failed!\n");
        return 1;
    }
    
    // Write actual data to the payload to prove pointer arithmetic is safe
    strcpy(block1, "Hello from my custom Win32 heap allocator!");
    printf("Data stored in Block 1: \"%s\"\n\n", block1);

    // 3. Test Allocation 2 (should trigger your split logic)
    printf("Allocating Block 2 (128 bytes payload)...\n");
    char *block2 = (char *)memory_alloc(128);
    if (block2 == NULL) {
        printf("Allocation 2 failed!\n");
        return 1;
    }
    strcpy(block2, "Second block data is looking solid.");
    printf("Data stored in Block 2: \"%s\"\n\n", block2);

    // 4. Test Freeing and Coalescing / Reuse
    printf("Freeing Block 1...\n");
    free_memory(block1); // Or whatever your free function is named

    printf("Allocating Block 3 (32 bytes payload) - should reuse/split Block 1's old space...\n");
    char *block3 = (char *)memory_alloc(32);
    if (block3 == NULL) {
        printf("Allocation 3 failed!\n");
        return 1;
    }
    strcpy(block3, "Reused space!");
    printf("Data stored in Block 3: \"%s\"\n\n", block3);

    printf("=== All tests passed successfully without crashing! ===\n");
    return 0;
}