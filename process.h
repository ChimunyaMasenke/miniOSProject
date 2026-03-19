#ifndef PROCESS_H
#define PROCESS_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdio.h>

#define MAX_PROCESSES 100

typedef enum { NEW, READY, RUNNING, WAITING, TERMINATED } ProcessState;

typedef struct {
  int id;
  int priority;   // 1 (High) to 5 (Low) for emergency level
  int burst_time; // total CPU time needed
  int remaining_time;
  int waiting_time;
  int turnaround_time;
  int memory_required;
  int ambulance_req;
  int fire_truck_req;
  int police_req;
  ProcessState state;
} PCB;

// Global process table
extern PCB process_table[MAX_PROCESSES];
extern int process_count;

// Function prototypes
void init_process_table();
int create_process(int priority, int burst_time, int memory_req, int amb_req,
                   int fire_req, int pol_req);
void display_process_table();
void terminate_process(int pid);
void suspend_process(int pid);

#ifdef __cplusplus
}
#endif

#endif // PROCESS_H
