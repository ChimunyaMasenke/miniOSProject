/*
 * logger.h - Interface for system event logging and console output coloring.
 */
#ifndef LOGGER_H
#define LOGGER_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdio.h>
#include <time.h>

#define LOG_FILE "system_log.txt"
#define RED "\x1b[31m"
#define RST "\x1b[0m"
#define GRN "\x1b[32m"
#define C "\033[1;36m"
#define Y "\033[1;33m"

void init_logger(); // Initializes the log file with a header
void log_event(const char *event); // Appends a timestamped event to the log file
void display_logs(); // Prints the contents of the log file to the console
void clear_logs(); // Resets the log file
void dbzSpinnerLoading();

#ifdef __cplusplus
}
#endif

#endif // LOGGER_H
