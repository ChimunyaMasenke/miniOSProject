/*
 * main.c - Command Line Interface (CLI) for the Emergency Response Centre OS.
 */
#include "file_manager.h"
#include "logger.h"
#include "memory.h"
#include "process.h"
#include "resource.h"
#include "scheduler.h"
#include <stdio.h>

// Helper to clear the standard input buffer to prevent looping on invalid input
void clear_input_buffer() {
  int c;
  while ((c = getchar()) != '\n' && c != EOF) {
  }
}

// Sub-menu for selecting and running scheduling algorithms
void handle_scheduler() {
  int tasks_available = 0;
  for (int i = 0; i < process_count; i++) {
    if (process_table[i].state != TERMINATED) {
      tasks_available = 1;
      break;
    }
  }

  if (!tasks_available) {
    printf(RED
           "No tasks available to schedule! Please create tasks first.\n" RST);
    return;
  }

  int sched_choice;
  printf("\n--- Select Scheduling Algorithm ---\n");
  printf("1. First Come First Serve (FCFS)\n");
  printf("2. Priority Scheduling\n");
  printf("Enter choice (1 or 2): ");
  if (scanf("%d", &sched_choice) != 1) {
    clear_input_buffer();
    sched_choice = 2; // Default to Priority
  }

  if (sched_choice == 1) {
    schedule_fcfs();
  } else if (sched_choice == 2) {
    schedule_priority();
  } else {
    printf(RED "Option not available!!\n" RST);
    return;
  }

  printf("\n--- Freeing Memory and Resources for Terminated Tasks ---\n");
  for (int i = 0; i < process_count; i++) {
    if (process_table[i].state == TERMINATED &&
        process_table[i].burst_time > 0) {
      release_resources(i, process_table[i].ambulance_req,
                        process_table[i].fire_truck_req,
                        process_table[i].police_req);
      free_memory(process_table[i].id);

      // Prevent double release in future scheduler runs
      process_table[i].ambulance_req = 0;
      process_table[i].fire_truck_req = 0;
      process_table[i].police_req = 0;
      process_table[i].burst_time = 0;
    }
  }
}

// Main entry point for the CLI; initializes subsystems and runs the menu loop
int main() {
  printf("--- OS Boot Sequence Initiated ---\n");

  // Initialize all subsystems
  init_logger();
  init_memory();
  init_resources(10, 5, 10); // max_amb, max_fire, max_pol
  init_process_table();
  init_filesystem();
  log_event("Emergency Response Centre started. Subsystems initialized.");

  int choice;
  while (1) {
    printf("\n--- Emergency Response Centre Main Menu ---\n");
    printf("1. Create Task\n");
    printf("2. View System Status\n");
    printf("3. View System Log\n");
    printf("4. Run Scheduler\n");
    printf("5. File Management\n");
    printf("6. Manage Processes (Suspend/Terminate)\n");
    printf("0. Exit\n");
    printf("Enter your choice: ");

    if (scanf("%d", &choice) != 1) {
      clear_input_buffer();
      printf(RED "Invalid input. Please enter a number.\n" RST);
      continue;
    }

    switch (choice) {
    case 1: {
      int keep_creating = 1;
      while (keep_creating) {
        if (process_count >= MAX_PROCESSES) {
          printf(RED "Maximum processes reached.\n" RST);
          break;
        }

        int priority, burst, mem, amb = 0, fire = 0, pol = 0;
        int resource_type, qty;

        printf("\n--- Create Emergency Task ---\n");
        printf("Enter priority (1=Highest, 5=Lowest): ");
        scanf("%d", &priority);
        printf("Enter burst time: ");
        scanf("%d", &burst);
        printf("Enter memory required (MB): ");
        scanf("%d", &mem);

        printf(
            "Select resource type (1=Ambulance, 2=Fire Truck, 3=Police Car): ");
        scanf("%d", &resource_type);
        printf("Enter number of vehicles required: ");
        scanf("%d", &qty);

        if (resource_type == 1)
          amb = qty;
        else if (resource_type == 2)
          fire = qty;
        else if (resource_type == 3)
          pol = qty;

        int pid = create_process(priority, burst, mem, amb, fire, pol);

        // Allocate memory immediately for this task
        int p_idx = process_count - 1;

        printf("Allocating Memory...\n");
        if (!allocate_memory(pid, mem)) {
          printf(RED "Failed to allocate memory for PID %d\n" RST, pid);
        }

        printf("Requesting Resources...\n");
        if (!request_resources(p_idx, amb, fire, pol)) {
          printf(RED "Failed to grant resources for PID %d (Unsafe or Not "
                     "enough)\n" RST,
                 pid);
        }

        log_event("Simulation process created from user input.");

        int next_choice;
        while (1) {
          printf("\n--- Task Created ---\n");
          printf("1. Execute Tasks\n");
          printf("2. Create another Task\n");
          printf("3. Return to Main Menu\n");
          printf("Enter choice: ");
          if (scanf("%d", &next_choice) != 1) {
            clear_input_buffer();
            continue;
          }
          break;
        }

        if (next_choice == 1) {
          handle_scheduler();
          keep_creating = 0;
        } else if (next_choice == 2) {
          keep_creating = 1;
        } else {
          keep_creating = 0;
        }
      }
      break;
    }
    case 2:
      display_process_table();
      display_memory_status();
      display_resources();
      break;
    case 3:
      display_logs();
      break;
    case 4:
      handle_scheduler();
      break;
    case 5: {
      int fm_choice;
      while (1) {
        printf("\n--- File Management ---\n");
        printf("1. Create File\n");
        printf("2. Delete File\n");
        printf("3. List Files / Disk Status\n");
        printf("4. Back to Main Menu\n");
        printf("Enter choice: ");
        if (scanf("%d", &fm_choice) != 1) {
          clear_input_buffer();
          continue;
        }

        if (fm_choice == 1) {
          char name[64];
          int size;
          printf("Enter file name: ");
          scanf("%63s", name);
          printf("Enter file size (MB): ");
          scanf("%d", &size);
          int res = create_file(name, size);
          if (res == 0)
            printf(GRN "File created successfully.\n" RST);
          else
            printf(RED "Failed to create file (Error %d).\n" RST, res);
        } else if (fm_choice == 2) {
          char name[64];
          printf("Enter file name to delete: ");
          scanf("%63s", name);
          int res = delete_file(name);
          if (res == 0)
            printf(GRN "File deleted successfully.\n" RST);
          else
            printf(RED "Failed to delete file.\n" RST);
        } else if (fm_choice == 3) {
          list_files();
        } else if (fm_choice == 4) {
          break;
        } else {
          printf(RED "Invalid choice.\n" RST);
        }
      }
      break;
    }
    case 6: {
      int mp_choice;
      while (1) {
        printf("\n--- Manage Processes ---\n");
        printf("1. Suspend Process\n");
        printf("2. Terminate Process\n");
        printf("3. Back to Main Menu\n");
        printf("Enter choice: ");
        if (scanf("%d", &mp_choice) != 1) {
          clear_input_buffer();
          continue;
        }

        if (mp_choice == 1) {
          int pid;
          printf("Enter PID to suspend: ");
          if (scanf("%d", &pid) == 1) {
            suspend_process(pid);
            printf(GRN "Process %d suspended succesfully!" RST, pid);
            log_event("Process suspended via CLI");
          } else {
            clear_input_buffer();
          }
        } else if (mp_choice == 2) {
          int pid;
          printf("Enter PID to terminate: ");
          if (scanf("%d", &pid) == 1) {
            terminate_process(pid);
            printf(GRN "Process %d suspended succesfully!" RST, pid);
            log_event("Process terminated via CLI");
          } else {
            clear_input_buffer();
          }
        } else if (mp_choice == 3) {
          break;
        } else {
          printf(RED "Invalid choice.\n" RST);
        }
      }
      break;
    }
    case 0:
      dbzSpinnerLoading();
      printf("--- Emergency Response Centre Shutdown ---\n");
      return 0;
    default:
      printf(RED "Invalid choice. Try again.\n" RST);
    }
  }
}