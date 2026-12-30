#ifndef STATE_H
#define STATE_H

#include "process.h"

/* Text form of a state, e.g. READY -> "READY". */
const char *getStateName(ProcessState state);

/* Return 1 if moving from one state to the other is allowed, else 0. */
int isValidTransition(ProcessState from, ProcessState to);

/* Return the RUNNING process, or NULL if the CPU is idle. */
Process *findRunningProcess(void);

/* The only function that changes a state after creation. It saves the
   CPU context when a process leaves RUNNING and restores it when a
   process enters RUNNING. Callers must check the change is allowed. */
void setProcessState(Process *process, ProcessState newState);

/* Menu action: ask for a PID and a new state. */
void changeProcessState(void);

#endif
