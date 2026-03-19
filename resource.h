#ifndef RESOURCE_H
#define RESOURCE_H

#ifdef __cplusplus
extern "C" {
#endif

#define NUM_RESOURCES 3

// R0: Ambulance, R1: Fire Truck, R2: Police
extern int available[NUM_RESOURCES];

void init_resources(int max_amb, int max_fire, int max_pol);
int request_resources(int pid, int req_amb, int req_fire, int req_pol);
void release_resources(int pid, int rel_amb, int rel_fire, int rel_pol);
void display_resources();

#ifdef __cplusplus
}
#endif

#endif // RESOURCE_H
