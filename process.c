/*
 * process.c - Implementation of process lifecycle management.
 */
#include "process.h"

PCB process_table[MAX_PROCESSES];
int process_count = 0;
int next_pid = 1;

// Initializes or resets the global process tracking variables
void init_process_table() {
    process_count = 0;
    next_pid = 1;
}

// Creates a new PCB, assigns a PID, and adds it to the process table
int create_process(int priority, int burst_time, int memory_req, int amb_req, int fire_req, int pol_req) {
    if (process_count >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached.\n");
        return -1;
    }

    PCB new_process;
    new_process.id = next_pid++;
    new_process.priority = priority;
    new_process.burst_time = burst_time;
    new_process.remaining_time = burst_time;
    new_process.waiting_time = 0;
    new_process.turnaround_time = 0;
    new_process.memory_required = memory_req;
    new_process.ambulance_req = amb_req;
    new_process.fire_truck_req = fire_req;
    new_process.police_req = pol_req;
    new_process.state = NEW;

    process_table[process_count++] = new_process;
    return new_process.id;
}

// Outputs a formatted table of all active and terminated processes
void display_process_table() {
    printf("\n--- Process Table ---\n");
    printf("PID\tPri\tBurst\tRem\tWait\tTurn\tMem\tAmb\tFire\tPol\tState\n");
    
    for (int i = 0; i < process_count; i++) {
        PCB p = process_table[i];
        const char *state_str = "UNKNOWN";
        switch (p.state) {
            case NEW: state_str = "NEW"; break;
            case READY: state_str = "READY"; break;
            case RUNNING: state_str = "RUNNING"; break;
            case WAITING: state_str = "WAITING"; break;
            case TERMINATED: state_str = "TERMINATED"; break;
        }

        printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%s\n",
               p.id, p.priority, p.burst_time, p.remaining_time,
               p.waiting_time, p.turnaround_time, p.memory_required,
               p.ambulance_req, p.fire_truck_req, p.police_req, state_str);
    }
}

// Marks a specific PID as TERMINATED
void terminate_process(int pid) {
    for (int i = 0; i < process_count; i++) {
        if (process_table[i].id == pid) {
            process_table[i].state = TERMINATED;
            return;
        }
    }
    printf("Error: Process %d not found to terminate.\n", pid);
}

// Marks a specific PID as WAITING (suspended)
void suspend_process(int pid) {
    for (int i = 0; i < process_count; i++) {
        if (process_table[i].id == pid) {
            process_table[i].state = WAITING;
            return;
        }
    }
    printf("Error: Process %d not found to suspend.\n", pid);
}
