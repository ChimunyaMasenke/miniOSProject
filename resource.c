/*
 * resource.c - Implementation of resource allocation and safety checks (Banker's Algorithm logic).
 */
#include "resource.h"
#include "logger.h"
#include "process.h"

int available[NUM_RESOURCES]; // [Ambulances, Fire Trucks, Police Cars]
int max_claim[MAX_PROCESSES] [NUM_RESOURCES]; // Max resources needed by a process
int allocation[MAX_PROCESSES][NUM_RESOURCES]; // Currently allocated resources
extern PCB process_table[MAX_PROCESSES];
extern int process_count;

// Seeds the system with the maximum available emergency vehicles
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
// Evaluates if the system is in a safe state (Deadlock avoidance)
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
// Processes a resource request; blocks the process (WAITING) if resources are unavailable
int request_resources(int p_index, int req_amb, int req_fire, int req_pol) {
  int request[NUM_RESOURCES] = {req_amb, req_fire, req_pol};
  char log_msg[256];

  // Set max claim when request is first made (simplification for simulation)
  // We assume the first request includes the total claims.
  if (max_claim[p_index][0] == 0 && max_claim[p_index][1] == 0 &&
      max_claim[p_index][2] == 0) {
    max_claim[p_index][0] = req_amb;
    max_claim[p_index][1] = req_fire;
    max_claim[p_index][2] = req_pol;
  }

  int fully_met = 1;
  for (int i = 0; i < NUM_RESOURCES; i++) {
    int grant = request[i] <= available[i] ? request[i] : available[i];
    available[i] -= grant;
    allocation[p_index][i] += grant;
    if (allocation[p_index][i] < max_claim[p_index][i]) {
      fully_met = 0;
    }
  }

  if (fully_met) {
    process_table[p_index].state = READY;
    sprintf(log_msg, "PID %d resources fully GRANTED. State is READY.", process_table[p_index].id);
    log_event(log_msg);
    return 1;
  } else {
    process_table[p_index].state = WAITING;
    sprintf(log_msg, "PID %d partially GRANTED resources (WAITING for more).", process_table[p_index].id);
    log_event(log_msg);
    return 0; // Means they are blocked
  }
}

// Frees resources back to the pool and checks if any waiting processes can now be satisfied
void release_resources(int p_index, int rel_amb, int rel_fire, int rel_pol) {
  int release[NUM_RESOURCES] = {rel_amb, rel_fire, rel_pol};
  char log_msg[128];
  for (int i = 0; i < NUM_RESOURCES; i++) {
    available[i] += release[i];
    allocation[p_index][i] -= release[i];
  }
  sprintf(log_msg, "PID %d released resources.", process_table[p_index].id);
  log_event(log_msg);

  // Auto-allocate to waiting tasks
  for (int i = 0; i < process_count; i++) {
    if (process_table[i].state == WAITING) {
      int fully_met = 1;
      for (int j = 0; j < NUM_RESOURCES; j++) {
        int need = max_claim[i][j] - allocation[i][j];
        if (need > 0) {
          int grant = need <= available[j] ? need : available[j];
          available[j] -= grant;
          allocation[i][j] += grant;
          if (allocation[i][j] < max_claim[i][j]) {
            fully_met = 0;
          }
        }
      }
      if (fully_met) {
        process_table[i].state = READY;
        sprintf(log_msg, "PID %d acquired remaining resources. State now READY.", process_table[i].id);
        log_event(log_msg);
      }
    }
  }
}

// Outputs current availability and per-process allocation tables
void display_resources() {
  printf("\n--- System Resources ---\n");
  printf("Available: Ambulances: %d | Fire Trucks: %d | Police Cars: %d\n",
         available[0], available[1], available[2]);
  printf("Allocation Table:\n");
  printf("PID\tAmb\tFire\tPol\n");
  for (int i = 0; i < process_count; i++) {
    if (process_table[i].state != TERMINATED) {
      printf("%d\t%d\t%d\t%d\n", process_table[i].id, allocation[i][0],
             allocation[i][1], allocation[i][2]);
    }
  }
  printf("------------------------\n");
}
