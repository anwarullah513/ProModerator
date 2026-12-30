#include <stdio.h>
#include "state.h"
#include "context_switch.h"

const char *getStateName(ProcessState state)
{
    switch (state) {
    case NEW:        return "NEW";
    case READY:      return "READY";
    case RUNNING:    return "RUNNING";
    case WAITING:    return "WAITING";
    case TERMINATED: return "TERMINATED";
    }
    return "UNKNOWN";
}

int isValidTransition(ProcessState from, ProcessState to)
{
    switch (from) {
    case NEW:        return to == READY;
    case READY:      return to == RUNNING;
    case RUNNING:    return to == WAITING || to == TERMINATED;
    case WAITING:    return to == READY;
    case TERMINATED: return 0;   /* terminated processes stay terminated */
    }
    return 0;
}

Process *findRunningProcess(void)
{
    int i;

    for (i = 0; i < processCount; i++) {
        if (processes[i].pcb.state == RUNNING) {
            return &processes[i];
        }
    }
    return NULL;
}

void setProcessState(Process *process, ProcessState newState)
{
    ProcessState oldState = process->pcb.state;

    if (oldState == RUNNING) {
        /* Pretend it did some work, then save where it got to. */
        simulateExecution(&process->pcb);
        saveContext(&process->pcb);
    }

    process->pcb.state = newState;

    if (newState == RUNNING) {
        restoreContext(&process->pcb);
    }
}

void changeProcessState(void)
{
    Process *p;
    Process *running;
    ProcessState newState;
    int pid;
    int choice;

    if (processCount == 0) {
        printf("No processes available.\n");
        return;
    }

    pid = readInt("Enter PID: ");
    p = findProcess(pid);
    if (p == NULL) {
        printf("Error: no process with PID %d.\n", pid);
        return;
    }

    printf("Current state of PID %d (%s): %s\n",
           pid, p->name, getStateName(p->pcb.state));

    if (p->pcb.state == TERMINATED) {
        printf("Error: a terminated process cannot change state.\n");
        return;
    }

    printf("New state: 1.NEW  2.READY  3.RUNNING  4.WAITING  5.TERMINATED\n");
    choice = readInt("Enter choice: ");
    if (choice < 1 || choice > 5) {
        printf("Error: invalid state choice.\n");
        return;
    }
    /* Menu numbers 1-5 match the enum values 0-4. */
    newState = (ProcessState)(choice - 1);

    if (!isValidTransition(p->pcb.state, newState)) {
        printf("Error: invalid transition %s -> %s.\n",
               getStateName(p->pcb.state), getStateName(newState));
        return;
    }

    running = findRunningProcess();
    if (newState == RUNNING && running != NULL) {
        printf("Error: PID %d is already RUNNING. Only one process can run.\n",
               running->pcb.pid);
        printf("Use 'Perform Context Switch' instead.\n");
        return;
    }

    setProcessState(p, newState);
    printf("Success: PID %d is now %s.\n", pid, getStateName(p->pcb.state));
}
