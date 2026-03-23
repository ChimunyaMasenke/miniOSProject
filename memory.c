/*
 * memory.c - Implementation of the First-Fit memory allocation strategy.
 */
#include "memory.h"
#include "logger.h"

MemoryBlock *memory_list = NULL;

// Clears any existing memory structures and creates a single large free block
void init_memory() {
  if (memory_list != NULL) {
    // Free existing list if re-initializing
    MemoryBlock *current = memory_list;
    while (current != NULL) {
      MemoryBlock *temp = current;
      current = current->next;
      free(temp);
    }
  }

  memory_list = (MemoryBlock *)malloc(sizeof(MemoryBlock));
  if (!memory_list) {
    printf("Error: Memory allocation failed for memory manager.\n");
    return;
  }

  memory_list->start_address = 0;
  memory_list->size = TOTAL_MEMORY;
  memory_list->is_free = 1;
  memory_list->process_id = -1;
  memory_list->next = NULL;
}

// First-Fit Allocation
// Searches the list for a free block that can hold the requested size, splitting if necessary
int allocate_memory(int pid, int size) {
  MemoryBlock *current = memory_list;
  char log_msg[128];

  while (current != NULL) {
    if (current->is_free && current->size >= size) {
      if (current->size > size) {
        // Split the block
        MemoryBlock *new_block = (MemoryBlock *)malloc(sizeof(MemoryBlock));
        if (!new_block) {
          printf("Error: Memory splitting failed.\n");
          return 0;
        }
        new_block->start_address = current->start_address + size;
        new_block->size = current->size - size;
        new_block->is_free = 1;
        new_block->process_id = -1;
        new_block->next = current->next;

        current->size = size;
        current->next = new_block;
      }

      current->is_free = 0;
      current->process_id = pid;
      sprintf(log_msg, "Memory allocated: %d MB to PID %d at addr %d", size,
              pid, current->start_address);
      log_event(log_msg);
      return 1; // Success
    }
    current = current->next;
  }

  sprintf(log_msg, "Memory allocation failed for PID %d (Requested %d MB)", pid,
          size);
  log_event(log_msg);
  return 0; // Failed
}

// Combines adjacent free memory blocks to prevent fragmentation
void merge_free_blocks() {
  MemoryBlock *current = memory_list;
  while (current != NULL && current->next != NULL) {
    if (current->is_free && current->next->is_free) {
      MemoryBlock *temp = current->next;
      current->size += temp->size;
      current->next = temp->next;
      free(temp);
    } else {
      current = current->next;
    }
  }
}

// Releases memory held by a process and triggers a merge of free blocks
void free_memory(int pid) {
  MemoryBlock *current = memory_list;
  char log_msg[128];

  while (current != NULL) {
    if (!current->is_free && current->process_id == pid) {
      current->is_free = 1;
      current->process_id = -1;
      sprintf(log_msg, "Memory freed for PID %d (%d MB)", pid, current->size);
      log_event(log_msg);
      merge_free_blocks();
      return;
    }
    current = current->next;
  }
}

// Prints the status of each memory partition
void display_memory_status() {
  printf("\n--- Memory Status (Total: %d MB) ---\n", TOTAL_MEMORY);
  printf("Status\tSize\tAddr\tPID\n");
  MemoryBlock *current = memory_list;
  int free_mem = 0;
  while (current != NULL) {
    printf("%s\t%d\t%d\t%d\n", current->is_free ? "FREE" : "USED",
           current->size, current->start_address,
           current->is_free ? -1 : current->process_id);
    if (current->is_free) {
      free_mem += current->size;
    }
    current = current->next;
  }
  printf("Total Free Memory: %d MB\n", free_mem);
  printf("------------------------------------\n");
}
