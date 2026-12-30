#ifndef PCB_H
#define PCB_H

#define NUM_REGISTERS 4

/* The one shared definition of process states, used by every module. */
typedef enum {
    NEW,
    READY,
    RUNNING,
    WAITING,
    TERMINATED
} ProcessState;

/* Process Control Block: what the OS remembers about a process. */
typedef struct {
    int pid;
    ProcessState state;
    int programCounter;
    int registers[NUM_REGISTERS];
    int priority;
} PCB;

/* Set up a fresh PCB: state NEW, PC and registers zero. */
void initializePCB(PCB *pcb, int pid, int priority);

/* Print the PCB of the process with the given PID. */
void displayProcessPCB(int pid);

#endif
