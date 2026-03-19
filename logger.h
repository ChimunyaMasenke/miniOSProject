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

void init_logger();
void log_event(const char *event);
void display_logs();
void clear_logs();

#ifdef __cplusplus
}
#endif

#endif // LOGGER_H
