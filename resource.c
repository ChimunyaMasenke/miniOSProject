#include <stdio.h>
#include "resource.h"
#include "process.h"
#include "logger.h"

int available[NUM_RESOURCES]; // [Ambulances, Fire Trucks, Police Cars]
int max_claim[MAX_PROCESSES][NUM_RESOURCES]; // Max resources needed by a process
int allocation[MAX_PROCESSES][NUM_RESOURCES]; // Currently allocated resources
extern PCB process_table[MAX_PROCESSES];
extern int process_count;

void init_resources(int max_amb, int max_fire, int max_pol) {
    available[0] = max_amb;
    available[1] = max_fire;
    available[2] = max_pol;

    for (int i = 0; i < MAX_PROCESSES; i++) {
        for (int j = 0; j < NUM_RESOURCES; j++) {
            max_claim[i][j] = 0;
            allocation[i][j] = 0;
        }
    }
}

// Check if a state is safe using Banker's Algorithm
int is_safe() {
    int work[NUM_RESOURCES];
    int finish[MAX_PROCESSES] = {0};

    for (int i = 0; i < NUM_RESOURCES; i++) {
        work[i] = available[i];
    }

    int count = 0;
    while (count < process_count) {
        int found = 0;
        for (int p = 0; p < process_count; p++) {
            if (finish[p] == 0) {
                int j;
                for (j = 0; j < NUM_RESOURCES; j++) {
                    int need = max_claim[p][j] - allocation[p][j];
                    if (need > work[j]) {
                        break;
                    }
                }
                if (j == NUM_RESOURCES) {
                    // Process can finish
                    for (int k = 0; k < NUM_RESOURCES; k++) {
                        work[k] += allocation[p][k];
                    }
                    finish[p] = 1;
                    found = 1;
                    count++;
                }
            }
        }
        if (found == 0) {
            return 0; // Not safe
        }
    }
    return 1; // Safe state
}

// Request resources for a process (pid here is the index in process_table)
int request_resources(int p_index, int req_amb, int req_fire, int req_pol) {
    int request[NUM_RESOURCES] = {req_amb, req_fire, req_pol};
    char log_msg[256];
    
    // Set max claim when request is first made (simplification for simulation)
    // We assume the first request includes the total claims.
    if (max_claim[p_index][0] == 0 && max_claim[p_index][1] == 0 && max_claim[p_index][2] == 0) {
         max_claim[p_index][0] = req_amb;
         max_claim[p_index][1] = req_fire;
         max_claim[p_index][2] = req_pol;
    }

    // Check if request exceeds available
    for (int i = 0; i < NUM_RESOURCES; i++) {
        if (request[i] > available[i]) {
            sprintf(log_msg, "Deadlock Avoidance: PID %d resource request denied (Not enough resources available).", process_table[p_index].id);
            log_event(log_msg);
            return 0; // Wait
        }
    }

    // Pretend to allocate
    for (int i = 0; i < NUM_RESOURCES; i++) {
        available[i] -= request[i];
        allocation[p_index][i] += request[i];
    }

    if (is_safe()) {
        sprintf(log_msg, "Deadlock Avoidance: PID %d resource request GRANTED.", process_table[p_index].id);
        log_event(log_msg);
        return 1; // Success
    } else {
        // Rollback
        for (int i = 0; i < NUM_RESOURCES; i++) {
            available[i] += request[i];
            allocation[p_index][i] -= request[i];
        }
        sprintf(log_msg, "Deadlock Avoidance: PID %d request denied (Banker's Algorithm: Unsafe State Detected).", process_table[p_index].id);
        log_event(log_msg);
        return 0; // Blocked
    }
}

void release_resources(int p_index, int rel_amb, int rel_fire, int rel_pol) {
    int release[NUM_RESOURCES] = {rel_amb, rel_fire, rel_pol};
    char log_msg[128];
    for (int i = 0; i < NUM_RESOURCES; i++) {
        available[i] += release[i];
        allocation[p_index][i] -= release[i];
    }
    sprintf(log_msg, "PID %d released resources.", process_table[p_index].id);
    log_event(log_msg);
}

void display_resources() {
    printf("\n--- System Resources ---\n");
    printf("Available: Ambulances: %d | Fire Trucks: %d | Police Cars: %d\n", available[0], available[1], available[2]);
    printf("Allocation Table:\n");
    printf("PID\tAmb\tFire\tPol\n");
    for (int i = 0; i < process_count; i++) {
        if (process_table[i].state != TERMINATED) {
             printf("%d\t%d\t%d\t%d\n", process_table[i].id, allocation[i][0], allocation[i][1], allocation[i][2]);
        }
    }
    printf("------------------------\n");
}
