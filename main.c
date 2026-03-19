#include <stdio.h>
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

  printf("--- Spawning Processes ---\n");
  // priority, burst_time, memory_req, amb_req, fire_req, pol_req
  // Note: priority 1 is highest, 5 is lowest
  int p1 = create_process(1, 10, 100, 1, 1, 1);
  int p2 = create_process(3,  5, 200, 0, 1, 0);
  int p3 = create_process(5, 15,  50, 0, 0, 0);
  int p4 = create_process(2, 20, 300, 2, 0, 1);
  
  log_event("Simulation processes created.");

  display_process_table();

  printf("\n--- Allocating Memory ---\n");
  allocate_memory(p1, process_table[0].memory_required);
  allocate_memory(p2, process_table[1].memory_required);
  allocate_memory(p3, process_table[2].memory_required);
  allocate_memory(p4, process_table[3].memory_required);
  
  display_memory_status();

  printf("\n--- Requesting Resources ---\n");
  // For requests, we pass the process table index (0, 1, 2, 3) 
  request_resources(0, process_table[0].ambulance_req, process_table[0].fire_truck_req, process_table[0].police_req);
  request_resources(1, process_table[1].ambulance_req, process_table[1].fire_truck_req, process_table[1].police_req);
  request_resources(2, process_table[2].ambulance_req, process_table[2].fire_truck_req, process_table[2].police_req);
  request_resources(3, process_table[3].ambulance_req, process_table[3].fire_truck_req, process_table[3].police_req);

  display_resources();

  // Run the scheduler
  schedule_priority();

  printf("\n--- Freeing Memory and Resources ---\n");
  // Using process index for resources and pid for memory
  release_resources(0, process_table[0].ambulance_req, process_table[0].fire_truck_req, process_table[0].police_req);
  free_memory(p1);
  
  release_resources(1, process_table[1].ambulance_req, process_table[1].fire_truck_req, process_table[1].police_req);
  free_memory(p2);
  
  release_resources(2, process_table[2].ambulance_req, process_table[2].fire_truck_req, process_table[2].police_req);
  free_memory(p3);
  
  release_resources(3, process_table[3].ambulance_req, process_table[3].fire_truck_req, process_table[3].police_req);
  free_memory(p4);

  display_memory_status();
  display_resources();

  // Show final logs
  display_logs();

  printf("--- Mini-OS Shutdown ---\n");
  return 0;
}