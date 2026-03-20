/*
 * scheduler.h - Interface for process scheduling algorithms.
 */
#ifndef SCHEDULER_H
#define SCHEDULER_H

#ifdef __cplusplus
extern "C" {
#endif

void schedule_fcfs();
void schedule_priority();

extern void (*state_change_callback)(void);

#ifdef __cplusplus
}
#endif

#endif // SCHEDULER_H
