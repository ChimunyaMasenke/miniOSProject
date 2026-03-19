#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#ifdef __cplusplus
extern "C" {
#endif

#define MAX_FILES 50
#define MAX_DISK_SIZE 10240

typedef struct {
    char name[64];
    int size;
    int is_active;
} File;

extern File file_system[MAX_FILES];
extern int current_disk_usage;

void init_filesystem();
int create_file(const char* name, int size);
int delete_file(const char* name);
void list_files();
int get_disk_usage();

#ifdef __cplusplus
}
#endif

#endif
