#include <stdio.h>
#include "process.h"
#include "state.h"

void initializePCB(PCB *pcb, int pid, int priority)
{
    int i;

    pcb->pid = pid;
    pcb->state = NEW;
    pcb->programCounter = 0;
    pcb->priority = priority;

    for (i = 0; i < NUM_REGISTERS; i++) {
        pcb->registers[i] = 0;
    }
}

void displayProcessPCB(int pid)
{
    Process *p = findProcess(pid);
    int i;

    if (p == NULL) {
        printf("Error: no process with PID %d.\n", pid);
        return;
    }

    printf("\n========== PROCESS PCB ==========\n");
    printf("PID             : %d\n", p->pcb.pid);
    printf("Process Name    : %s\n", p->name);
    printf("Priority        : %d\n", p->pcb.priority);
    printf("State           : %s\n", getStateName(p->pcb.state));
    printf("Program Counter : %d\n", p->pcb.programCounter);
    printf("CPU Registers   :\n");

    for (i = 0; i < NUM_REGISTERS; i++) {
        printf("  R%d = %d\n", i, p->pcb.registers[i]);
    }

    if (p->pcb.state == RUNNING) {
        printf("Note: this process is RUNNING. The PCB holds the context\n");
        printf("that was last saved; it is updated when the process leaves\n");
        printf("the CPU.\n");
    }
    printf("=================================\n");
}
