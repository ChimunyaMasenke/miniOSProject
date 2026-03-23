/*
 * memory.h - Dynamic memory allocation simulation (First-Fit).
 */
#ifndef MEMORY_H
#define MEMORY_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdio.h>
#include <stdlib.h>

#define TOTAL_MEMORY 1024 // e.g., 1024 MB

// Linked list node for tracking memory partitions
typedef struct MemoryBlock {
  int start_address;
  int size;
  int is_free;
  int process_id; // -1 if free
  struct MemoryBlock *next;
} MemoryBlock;

void init_memory(); // Sets up initial free memory pool
int allocate_memory(int pid, int size); // Finds and splits a block for a process
void free_memory(int pid); // Releases memory for a process and merges free blocks
void display_memory_status(); // Shows current memory layout and free space

#ifdef __cplusplus
}
#endif

#endif // MEMORY_H
