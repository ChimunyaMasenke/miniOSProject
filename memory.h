#ifndef MEMORY_H
#define MEMORY_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdio.h>
#include <stdlib.h>

#define TOTAL_MEMORY 1024 // e.g., 1024 MB

typedef struct MemoryBlock {
  int start_address;
  int size;
  int is_free;
  int process_id; // -1 if free
  struct MemoryBlock *next;
} MemoryBlock;

void init_memory();
int allocate_memory(int pid, int size);
void free_memory(int pid);
void display_memory_status();

#ifdef __cplusplus
}
#endif

#endif // MEMORY_H
