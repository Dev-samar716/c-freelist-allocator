#include <stdio.h>
#include <stdlib.h>
#include "windows.h"

int main() {
   #define BATCH_SIZE 10000
   #define ROUNDS 1000
   LARGE_INTEGER frequency, start, end;
   void *pointers[BATCH_SIZE];
   double elapsed_seconds_dataset[ROUNDS];
   double elapsed_seconds_sum = 0.0;
   double elapsed_seconds_mean = 0.0;
    
   // Checking if the API is working
   if(!QueryPerformanceFrequency(&frequency)) {
       fprintf(stderr, "QueryPerformanceFrequency failed: %lu\n", GetLastError());
       return 1;
   }
    // Warm up round
   for(int i = 0; i < BATCH_SIZE; i++) {
       pointers[i] = malloc(64);
   }

   // Releasing all the memory allocated in the warm-up
   for(int i = 0; i < BATCH_SIZE; i++) {
       free(pointers[i]);
   }
   
   // Core block starts from here
   for(int j = 0; j < ROUNDS; j++) {
   // Start the counter
   QueryPerformanceCounter(&start);
   
   // Run the allocation function ten thousand times
   for(int i = 0; i < BATCH_SIZE; i++) {
       pointers[i] = malloc(64);
   }
   // end the counter
   QueryPerformanceCounter(&end);

   // free all the allocated memory(2MB)
   for(int i = 0; i < BATCH_SIZE; i++) {
       free(pointers[i]);
   }

   // Calculate elapsed time
    LONGLONG elapsed_ticks = end.QuadPart - start.QuadPart;

    double elapsed_seconds =
        (double)elapsed_ticks / frequency.QuadPart;
    
    elapsed_seconds_dataset[j] = elapsed_seconds;
     
   }

   // Calculating the sum
   for(int j = 0; j < ROUNDS; j++) {
       elapsed_seconds_sum += elapsed_seconds_dataset[j];
   }
   // Calculating the mean
      elapsed_seconds_mean = elapsed_seconds_sum / ROUNDS;
    
    // Print the results
    printf("Total allocations: %d\n", BATCH_SIZE * ROUNDS);
    printf("Total rounds: %d\n", ROUNDS);
    printf("Mean time taken for %d allocations: %f seconds\n", BATCH_SIZE, elapsed_seconds_mean);

}