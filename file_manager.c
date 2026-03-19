#include "file_manager.h"
#include "logger.h"
#include <stdio.h>
#include <string.h>

File file_system[MAX_FILES];
int current_disk_usage = 0;

void init_filesystem() {
  for (int i = 0; i < MAX_FILES; i++) {
    file_system[i].is_active = 0;
    file_system[i].size = 0;
    memset(file_system[i].name, 0, 64);
  }
  current_disk_usage = 0;
  log_event("File system initialized (Capacity: 10240 MB).");
}

int create_file(const char *name, int size) {
  if (size <= 0)
    return -4;

  if (current_disk_usage + size > MAX_DISK_SIZE) {
    printf(RED "File creation failed: Disk Full!!" RST);
    log_event("File creation failed: Disk Full");
    return -1;
  }

  for (int i = 0; i < MAX_FILES; i++) {
    if (file_system[i].is_active && strcmp(file_system[i].name, name) == 0) {
      log_event("File creation failed: File already exists");
      return -2;
    }
  }

  for (int i = 0; i < MAX_FILES; i++) {
    if (!file_system[i].is_active) {
      strncpy(file_system[i].name, name, 63);
      file_system[i].name[63] = '\0';
      file_system[i].size = size;
      file_system[i].is_active = 1;
      current_disk_usage += size;

      char msg[128];
      snprintf(msg, sizeof(msg), GRN "File created: %s (%d MB)", name, size);
      log_event(msg);
      return 0;
    }
  }
  log_event("File creation failed: Max files reached");
  return -3;
}

int delete_file(const char *name) {
  for (int i = 0; i < MAX_FILES; i++) {
    if (file_system[i].is_active && strcmp(file_system[i].name, name) == 0) {
      file_system[i].is_active = 0;
      current_disk_usage -= file_system[i].size;

      char msg[128];
      snprintf(msg, sizeof(msg), GRN "File deleted: %s" RST, name);
      log_event(msg);
      return 0;
    }
  }
  log_event(RED "File deletion failed: File not found" RST);
  return -1;
}

void list_files() {
  printf("\n--- File System Directory ---\n");
  printf("%-20s | %-10s\n", "File Name", "Size (MB)");
  printf("----------------------------------------\n");
  int count = 0;
  for (int i = 0; i < MAX_FILES; i++) {
    if (file_system[i].is_active) {
      printf("%-20s | %d\n", file_system[i].name, file_system[i].size);
      count++;
    }
  }
  if (count == 0) {
    printf(RED "No files found on disk.\n" RST);
  }
  printf("----------------------------------------\n");
  printf("Disk Usage: %d / %d MB\n", current_disk_usage, MAX_DISK_SIZE);
}

int get_disk_usage() { return current_disk_usage; }
