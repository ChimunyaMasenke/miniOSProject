/*
 * gui_main.cpp - Graphical User Interface (GUI) for the OS simulation using FLTK.
 */
#include <FL/Fl.H>
#include <FL/Fl_Double_Window.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Browser.H>
#include <FL/Fl_Box.H>
#include <FL/fl_ask.H>
//#include <string>
//#include <sstream>
#include <cstdlib>

#include "logger.h"
#include "memory.h"
#include "process.h"
#include "resource.h"
#include "scheduler.h"
#include "file_manager.h"

Fl_Browser *process_browser;
Fl_Browser *log_browser;
Fl_Box *memory_status_box;
Fl_Box *resource_status_box;
Fl_Box *file_status_box;

// Refreshes all UI components with the latest system state (processes, resources, logs)
void update_ui() {
    process_browser->clear();
    process_browser->add("PID\tPri\tBurst\tRem\tWait\tTurn\tMem\tAmb\tFire\tPol\tState");
    for (int i = 0; i < process_count; i++) {
        PCB p = process_table[i];
        const char *state_str = "UNKNOWN";
        switch (p.state) {
            case NEW: state_str = "NEW"; break;
            case READY: state_str = "READY"; break;
            case RUNNING: state_str = "RUNNING"; break;
            case WAITING: state_str = "WAITING"; break;
            case TERMINATED: state_str = "TERMINATED"; break;
        }
        char buf[256];
        snprintf(buf, sizeof(buf), "%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%s",
               p.id, p.priority, p.burst_time, p.remaining_time,
               p.waiting_time, p.turnaround_time, p.memory_required,
               p.ambulance_req, p.fire_truck_req, p.police_req, state_str);
        process_browser->add(buf);
    }
    
    memory_status_box->copy_label("Memory Allocated: Please refer to terminal output for deep memory tree dump.");
    
    char res_buf[128];
    snprintf(res_buf, sizeof(res_buf), "Resources - Amb: %d | Fire: %d | Pol: %d", 
             available[0], available[1], available[2]);
    resource_status_box->copy_label(res_buf);
    
    char disk_buf[128];
    snprintf(disk_buf, sizeof(disk_buf), "Disk Usage: %d / %d MB", get_disk_usage(), MAX_DISK_SIZE);
    file_status_box->copy_label(disk_buf);
    
    log_browser->clear();
    FILE *f = fopen(LOG_FILE, "r");
    if (f) {
        char line[256];
        while (fgets(line, sizeof(line), f)) {
            line[strcspn(line, "\n")] = 0;
            log_browser->add(line);
        }
        fclose(f);
        log_browser->bottomline(log_browser->size());
    }
}

// Callback for the "Create Task" button; prompts user for process parameters
void cb_create_task(Fl_Widget*, void*) {
    const char* val = fl_input("Enter priority (1=Highest, 5=Lowest):", "3");
    if (!val) return;
    int priority = atoi(val);

    val = fl_input("Enter burst time:", "50");
    if (!val) return;
    int burst = atoi(val);

    val = fl_input("Enter memory required (MB):", "100");
    if (!val) return;
    int mem = atoi(val);

    val = fl_input("Select resource type (1=Ambulance, 2=Fire Truck, 3=Police Car):", "1");
    if (!val) return;
    int resource_type = atoi(val);

    val = fl_input("Enter number of vehicles required:", "1");
    if (!val) return;
    int qty = atoi(val);

    int amb = 0, fire = 0, pol = 0;
    if (resource_type == 1) amb = qty;
    else if (resource_type == 2) fire = qty;
    else if (resource_type == 3) pol = qty;
    
    int pid = create_process(priority, burst, mem, amb, fire, pol);
    if(pid == -1) {
        fl_alert("Max processes reached!");
        return;
    }
    
    int p_idx = process_count - 1;
    if (!allocate_memory(pid, mem)) {
        log_event("Failed to allocate memory");
        fl_alert("Failed to allocate memory for PID %d", pid);
    } 
    if (!request_resources(p_idx, amb, fire, pol)) {
        log_event("Failed to allocate resources");
        fl_alert("Failed to grant resources for PID %d (Unsafe or Not enough)", pid);
    } else {
        log_event("Simulation process created via GUI input.");
    }
    update_ui();
}

// Common cleanup logic for freeing resources and memory after scheduler execution
void run_scheduler_cleanup() {
    for (int i = 0; i < process_count; i++) {
        if (process_table[i].state == TERMINATED && process_table[i].burst_time > 0) {
            release_resources(i, process_table[i].ambulance_req,
                              process_table[i].fire_truck_req,
                              process_table[i].police_req);
            free_memory(process_table[i].id);

            process_table[i].ambulance_req = 0;
            process_table[i].fire_truck_req = 0;
            process_table[i].police_req = 0;
            process_table[i].burst_time = 0;
        }
    }
    update_ui();
}

void cb_run_scheduler_fcfs(Fl_Widget*, void*) {
    schedule_fcfs();
    run_scheduler_cleanup();
}

void cb_run_scheduler_priority(Fl_Widget*, void*) {
    schedule_priority();
    run_scheduler_cleanup();
}

void cb_suspend_task(Fl_Widget*, void*) {
    const char* val = fl_input("Enter PID to suspend:", "1");
    if (!val) return;
    int pid = atoi(val);
    suspend_process(pid);
    update_ui();
}

void cb_terminate_task(Fl_Widget*, void*) {
    const char* val = fl_input("Enter PID to terminate:", "1");
    if (!val) return;
    int pid = atoi(val);
    terminate_process(pid);
    update_ui();
}

void cb_manage_files(Fl_Widget*, void*) {
    int choice = fl_choice("File Management", "Cancel", "Create File", "Delete File");
    if (choice == 1) {
        const char* val = fl_input("Enter file name:", "log.txt");
        if (!val) return;
        char name[64];
        strncpy(name, val, 63); name[63] = '\0';
        
        val = fl_input("Enter file size (MB):", "10");
        if (!val) return;
        int size = atoi(val);
        
        int res = create_file(name, size);
        if (res == 0) fl_message("File created successfully.");
        else fl_alert("Failed to create file (Error %d).", res);
    } else if (choice == 2) {
        const char* val = fl_input("Enter file name to delete:", "log.txt");
        if (!val) return;
        char name[64];
        strncpy(name, val, 63); name[63] = '\0';
        
        int res = delete_file(name);
        if (res == 0) fl_message("File deleted successfully.");
        else fl_alert("Failed to delete file.");
    }
    update_ui();
}

// Callback invoked by the scheduler simulation to update the GUI in real-time
void gui_state_change_cb() {
    update_ui();
    Fl::check(); // redraw and process events
}

int main() {
    init_logger();
    init_memory();
    init_resources(10, 5, 10);
    init_process_table();
    init_filesystem();
    
    state_change_callback = gui_state_change_cb;
    
    Fl_Double_Window *win = new Fl_Double_Window(800, 600, "miniOS Emergency Response Centre");
    
    Fl_Button *btn_create = new Fl_Button(10, 10, 150, 30, "Create Task");
    btn_create->callback(cb_create_task);
    
    Fl_Button *btn_schedule_fcfs = new Fl_Button(170, 10, 160, 30, "Run Scheduler (FCFS)");
    btn_schedule_fcfs->callback(cb_run_scheduler_fcfs);
    
    Fl_Button *btn_schedule_prio = new Fl_Button(340, 10, 180, 30, "Run Scheduler (Priority)");
    btn_schedule_prio->callback(cb_run_scheduler_priority);
    
    resource_status_box = new Fl_Box(530, 10, 260, 30, "Resources");
    resource_status_box->box(FL_UP_BOX);
    
    process_browser = new Fl_Browser(10, 50, 780, 250, "Process Table");
    const int widths[] = {40, 40, 50, 50, 50, 50, 50, 40, 40, 40, 100, 0};
    process_browser->column_widths(widths);
    process_browser->column_char('\t');
    process_browser->type(FL_MULTI_BROWSER);
    
    memory_status_box = new Fl_Box(10, 310, 780, 30, "Memory Status");
    memory_status_box->box(FL_UP_BOX);
    
    log_browser = new Fl_Browser(10, 350, 780, 200, "System Logs");
    log_browser->type(FL_MULTI_BROWSER);
    
    Fl_Button *btn_file_mgr = new Fl_Button(10, 560, 150, 30, "Manage Files");
    btn_file_mgr->callback(cb_manage_files);
    
    Fl_Button *btn_suspend = new Fl_Button(170, 560, 160, 30, "Suspend Task");
    btn_suspend->callback(cb_suspend_task);
    
    Fl_Button *btn_terminate = new Fl_Button(340, 560, 160, 30, "Terminate Task");
    btn_terminate->callback(cb_terminate_task);
    
    file_status_box = new Fl_Box(510, 560, 280, 30, "Disk: 0 / 10240 MB");
    file_status_box->box(FL_UP_BOX);
    
    win->end();
    win->show();
    
    update_ui();
    
    return Fl::run();
}
