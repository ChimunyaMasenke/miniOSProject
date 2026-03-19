#include <stdio.h>
#include <stdlib.h>
#include "logger.h"
#include "memory.h"
#include "process.h"
#include "resource.h"
#include "scheduler.h"

int main() {
  printf("--- Mini-OS Boot Sequence Initiated ---\n");

  // Initialize all subsystems
  init_logger();
  init_memory();
  init_resources(10, 5, 10); // max_amb, max_fire, max_pol
  init_process_table();
  
  log_event("Mini-OS started. Subsystems initialized.");

  int num_tasks = 0;
  printf("Enter number of emergency tasks to simulate: ");
  if (scanf("%d", &num_tasks) != 1 || num_tasks <= 0) {
      printf("Invalid number of tasks.\n");
      return 1;
  }

  int *pids = (int*)malloc(num_tasks * sizeof(int));
  if (!pids) {
      printf("Memory allocation failed.\n");
      return 1;
  }

  for (int i = 0; i < num_tasks; i++) {
      int priority, burst, mem, amb = 0, fire = 0, pol = 0;
      int resource_type, qty;
      printf("\n--- Emergency Task %d ---\n", i + 1);
      printf("Enter priority (1=Highest, 5=Lowest): ");
      scanf("%d", &priority);
      printf("Enter burst time: ");
      scanf("%d", &burst);
      printf("Enter memory required (MB): ");
      scanf("%d", &mem);
      
      printf("Select resource type (1=Ambulance, 2=Fire Truck, 3=Police Car): ");
      scanf("%d", &resource_type);
      printf("Enter number of vehicles required: ");
      scanf("%d", &qty);
      
      if (resource_type == 1) amb = qty;
      else if (resource_type == 2) fire = qty;
      else if (resource_type == 3) pol = qty;

      pids[i] = create_process(priority, burst, mem, amb, fire, pol);
  }
  
  log_event("Simulation processes created from user input.");

  display_process_table();

  printf("\n--- Allocating Memory ---\n");
  for (int i = 0; i < num_tasks; i++) {
      allocate_memory(pids[i], process_table[i].memory_required);
  }
  
  display_memory_status();

  printf("\n--- Requesting Resources ---\n");
  // For requests, we pass the process table index (which is i)
  for (int i = 0; i < num_tasks; i++) {
      request_resources(i, process_table[i].ambulance_req, process_table[i].fire_truck_req, process_table[i].police_req);
  }

  display_resources();

  int sched_choice;
  printf("\n--- Select Scheduling Algorithm ---\n");
  printf("1. First Come First Serve (FCFS)\n");
  printf("2. Priority Scheduling\n");
  printf("Enter choice (1 or 2): ");
  if (scanf("%d", &sched_choice) != 1) {
      sched_choice = 2; // Default to Priority
  }

  // Run the scheduler
  if (sched_choice == 1) {
      schedule_fcfs();
  } else {
      schedule_priority();
  }

  printf("\n--- Freeing Memory and Resources ---\n");
  for (int i = 0; i < num_tasks; i++) {
      release_resources(i, process_table[i].ambulance_req, process_table[i].fire_truck_req, process_table[i].police_req);
      free_memory(pids[i]);
  }

  display_memory_status();
  display_resources();

  // Show final logs
  display_logs();

  free(pids);
  printf("--- Mini-OS Shutdown ---\n");
  return 0;
}