# ProModerator

An Operating Systems academic project in C. It simulates how an OS manages
processes: creation, PCBs, state changes, context switching and termination.
It is a simulation only; no real processes or CPU registers are touched.

## Build and run

    install MSYS2
    pacman -S mingw-w64-ucrt-x86_64-gcc     #gcc insatalling
    pacman -S make    # make installing
    make          # build
    make run      # build and run
    make clean    # remove the program

Without make:

    gcc main.c src/*.c -Iinclude -o process_manager
    ./process_manager

## Files

| Module            | Responsibility                                  |
| ----------------- | ----------------------------------------------- |
| `main.c`          | Menu loop                                       |
| `process`         | Process table, creation, listing, input helpers |
| `pcb`             | PCB structure, initialization, display          |
| `state`           | State names, valid transitions, state changes   |
| `context_switch`  | Simulated CPU, save/restore, manual switch      |
| `process_control` | Termination                                     |

## Process states

    NEW --> READY --> RUNNING --> TERMINATED
              ^          |
              |          v
              +------ WAITING

The context switch (menu 5) also moves the old process RUNNING -> READY.

## How the context switch works

1. Find the RUNNING process.
2. You pick a READY process (manual selection, no scheduling algorithm).
3. The old process "executes" (PC and registers change), its context is
   saved to its PCB, and it becomes READY.
4. The new process's context is restored from its PCB and it becomes RUNNING.

If the CPU is idle, the chosen process is simply dispatched.

## Design decisions

- State is stored only in the PCB, so it can never be out of sync.
- At most one process is RUNNING.
- Context is saved whenever a process leaves RUNNING, for any reason.
- "Terminate Process" (menu 6) works on any process that is not already
  terminated. "Change Process State" (menu 4) allows only the transitions
  shown above.
- Terminated processes stay in the table. PIDs are never reused, and the
  table holds 100 processes in total per run.
<<<<<<< HEAD
=======

## Sample session

Create two processes, then: change PID 1 to READY, PID 2 to READY, use
Context Switch to run PID 1, switch to PID 2, then switch back to PID 1.
PID 1 gets back exactly the PC and registers that were saved for it.
>>>>>>> origin/master
