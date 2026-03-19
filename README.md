# miniOS - Emergency Response Centre

miniOS is an operating system simulation built in C/C++ around an Emergency Response Centre context. It mimics core OS functionalities such as scheduling, memory allocation, resource management, and file management through the lens of tracking emergency tasks. 

Both a Command Line Interface (CLI) and a Graphical User Interface (GUI) are available for interacting with the simulation.

## Features

- **Process Management**: Create and track emergency tasks (processes) with varying priorities, memory needs, and burst times.
- **Scheduling Algorithms**: Supports:
  - First Come First Serve (FCFS)
  - Priority Scheduling
- **Memory Management**: Simulates memory allocation constraints and utilization for queued tasks.
- **Resource Management**: Strictly tracks allocations for finite real-world resources to prevent deadlocks:
  - Ambulances
  - Fire Trucks
  - Police Cars
- **File Management**: Integrated, simulated flat-file system (10GB capacity limit) to manage incident logs and reports.
- **Logging Subsystem**: Persistent logging structure tracking all major system events to `system_log.txt`.

## Prerequisites & Build Requirements

- C/C++ Toolchain (`gcc` and `g++`)
- `make` for dependency tracking and build execution
- [FLTK](https://www.fltk.org/) (Fast Light Toolkit) for building the GUI (`minios_gui`). 

## Installation & Compilation

1. **Install FLTK (if building the GUI version):**
   *(macOS Example)*
   ```bash
   brew install fltk
   ```

2. **Compile the applications:**
   Simply run `make` at the root directory.
   ```bash
   make
   ```

3. **Clean build files (optional):**
   ```bash
   make clean
   ```

## Usage

After compiling, you will have two executables produced:

### 1. The CLI Application
A fully functional terminal-based interactive menu for stepping through the OS functions:
```bash
./emergency_response_centre
```

### 2. The GUI Application
A visual, FLTK-driven interface to track the live process table, memory limits, and current physical resources.
```bash
./minios_gui
```

### App Navigation
- **Create Task**: Define custom constraints (memory required, priority level, burst time, resource type/quantity) for an incoming emergency process.
- **Run Scheduler**: Steps the execution forward; processes complete their queued tasks and release their held resources/memory back to the pool system.
- **Manage Files**: Interact with the disk subsystem directly to allocate space for documents.
