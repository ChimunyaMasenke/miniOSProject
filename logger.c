/*
 * logger.c - Implementation of the persistent system logging subsystem.
 */
#include "logger.h"

// Creates or overwrites the log file with a starting message
void init_logger() {
  FILE *file = fopen(LOG_FILE, "w");
  if (file) {
    fprintf(file, "--- Emergency Response Centre System Log ---\n");
    fclose(file);
  }
}

// Writes an event with the current local time to the system log
void log_event(const char *event) {
  FILE *file = fopen(LOG_FILE, "a");
  if (file) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    fprintf(file, "[%02d:%02d:%02d] %s\n", t->tm_hour, t->tm_min, t->tm_sec,
            event);
    fclose(file);
  }
}

// Reads and outputs the entire system log to the standard output
void display_logs() {
  FILE *file = fopen(LOG_FILE, "r");
  if (file) {
    printf("\n--- System Logs ---\n");
    char line[256];
    while (fgets(line, sizeof(line), file)) {
      printf("%s", line);
    }
    fclose(file);
    printf("-------------------\n");
  } else {
    printf("Log file not found.\n");
  }
}

void clear_logs() {
  init_logger();
  printf("Logs cleared.\n");
}
