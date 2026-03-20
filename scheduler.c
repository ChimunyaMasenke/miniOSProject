/*
 * scheduler.c - Implements FCFS and Priority scheduling with simulated delays.
 */
#include "scheduler.h"
#include "process.h"
#include "logger.h"

extern PCB process_table[MAX_PROCESSES];
extern int process_count;

#include <unistd.h>

void (*state_change_callback)(void) = NULL;

void simulate_delay() {
    usleep(500000); // 0.5s delay
    if (state_change_callback) {
        state_change_callback();
    } else {
        fflush(stdout);
    }
}

// Helper to calculate turnaround and waiting times
// Calculates and displays average performance data for completed tasks
void calculate_metrics() {
    float total_wait = 0, total_turnaround = 0;
    int completed_count = 0;

    for (int i = 0; i < process_count; i++) {
        if (process_table[i].state == TERMINATED && process_table[i].turnaround_time > 0) {
            total_wait += process_table[i].waiting_time;
            total_turnaround += process_table[i].turnaround_time;
            completed_count++;
        }
    }

    if (completed_count > 0) {
        printf("\n--- Scheduling Metrics ---\n");
        printf("Average Waiting Time: %.2f\n", total_wait / completed_count);
        printf("Average Turnaround Time: %.2f\n", total_turnaround / completed_count);
        printf("CPU Utilization: 100%% (Simulation)\n");
        printf("--------------------------\n");
        
        char log_msg[128];
        sprintf(log_msg, "Metrics: Avg WT=%.2f, Avg TT=%.2f", total_wait / completed_count, total_turnaround / completed_count);
        log_event(log_msg);
    }
}

// First Come First Serve (FCFS) Scheduling
// Schedules processes in the order they were created (First-Come, First-Served)
void schedule_fcfs() {
    printf("\nRunning FCFS Scheduling...\n");
    log_event("Started FCFS Scheduling.");

    int current_time = 0;

    for (int i = 0; i < process_count; i++) {
        if (process_table[i].state == NEW || process_table[i].state == READY) {
            process_table[i].state = RUNNING;
            simulate_delay();
            printf("Process PID %d is RUNNING (Burst: %d)...\n", process_table[i].id, process_table[i].burst_time);
            
            // Wait time is how long it took before starting
            process_table[i].waiting_time = current_time;
            
            // Simulate execution
            current_time += process_table[i].burst_time;
            process_table[i].remaining_time = 0;
            process_table[i].turnaround_time = process_table[i].waiting_time + process_table[i].burst_time;
            
            simulate_delay();
            process_table[i].state = TERMINATED;
            printf("Process PID %d TERMINATED.\n", process_table[i].id);
            simulate_delay();
        }
    }
    
    calculate_metrics();
}

// Non-Preemptive Priority Scheduling (Lower number = Higher Priority)
// Schedules processes based on priority (lower number = higher priority)
void schedule_priority() {
    printf("\nRunning Priority Scheduling...\n");
    log_event("Started Priority Scheduling.");

    int current_time = 0;
    int completed = 0;
    int to_schedule = 0;
    
    // Count how many processes need scheduling
    for(int i = 0; i< process_count; i++) {
         if (process_table[i].state == NEW || process_table[i].state == READY) {
             to_schedule++;
         }
    }

    while (completed < to_schedule) {
        int highest_priority_idx = -1;
        int highest_priority = 9999; // Arbitrary high number represents low priority

        // Find the eligible process with the highest priority
        for (int i = 0; i < process_count; i++) {
            if (process_table[i].state == NEW || process_table[i].state == READY) {
                if (process_table[i].priority < highest_priority) {
                    highest_priority = process_table[i].priority;
                    highest_priority_idx = i;
                }
            }
        }

        if (highest_priority_idx != -1) {
            int i = highest_priority_idx;
            process_table[i].state = RUNNING;
            simulate_delay();
            printf("Process PID %d is RUNNING (Priority: %d, Burst: %d)...\n", process_table[i].id, process_table[i].priority, process_table[i].burst_time);
            
            process_table[i].waiting_time = current_time;
            current_time += process_table[i].burst_time;
            process_table[i].remaining_time = 0;
            process_table[i].turnaround_time = process_table[i].waiting_time + process_table[i].burst_time;
            
            simulate_delay();
            process_table[i].state = TERMINATED;
            printf("Process PID %d TERMINATED.\n", process_table[i].id);
            simulate_delay();
            completed++;
        } else {
            // CPU Idle (Should not happen in this simple non-arrival simulation)
            current_time++; 
        }
    }

    calculate_metrics();
}
