/*
 * file_manager.h - Interface for the simulated flat file system.
 */
#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#ifdef __cplusplus
extern "C" {
#endif

#define MAX_FILES 50
#define MAX_DISK_SIZE 10240

// Metadata for a simulated file on disk
typedef struct {
    char name[64];
    int size;
    int is_active;
} File;

extern File file_system[MAX_FILES];
extern int current_disk_usage;

void init_filesystem(); // Wipes the simulated disk and resets counters
int create_file(const char* name, int size); // Allocates a new file if space permits
int delete_file(const char* name); // Removes a file and reclaims its disk space
void list_files(); // Displays all files currently stored and disk usage
int get_disk_usage(); // Returns the total MB used on the simulated disk

#ifdef __cplusplus
}
#endif

#endif
