/*
 * resource.h - Interface for managing specialized emergency resources (Ambulance, Fire, Police).
 */
#ifndef RESOURCE_H
#define RESOURCE_H

#ifdef __cplusplus
extern "C" {
#endif

#define NUM_RESOURCES 3

// R0: Ambulance, R1: Fire Truck, R2: Police
extern int available[NUM_RESOURCES];

void init_resources(int max_amb, int max_fire, int max_pol); // Sets initial resource pool sizes
int request_resources(int pid, int req_amb, int req_fire, int req_pol); // Attempts to allocate resources to a process
void release_resources(int pid, int rel_amb, int rel_fire, int rel_pol); // Returns resources to the system pool
void display_resources(); // Prints current allocation and availability status

#ifdef __cplusplus
}
#endif

#endif // RESOURCE_H
