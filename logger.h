#ifndef LOGGER_H
#define LOGGER_H

#include <stdio.h>
#include <time.h>

#define LOG_FILE "system_log.txt"

void init_logger();
void log_event(const char *event);
void display_logs();
void clear_logs();

#endif // LOGGER_H
