#include <stdio.h>
#include "process_control.h"
#include "process.h"
#include "state.h"

int terminateProcess(int pid)
{
    Process *p = findProcess(pid);

    if (p == NULL) {
        printf("Error: no process with PID %d.\n", pid);
        return 0;
    }
    if (p->pcb.state == TERMINATED) {
        printf("Error: PID %d is already TERMINATED.\n", pid);
        return 0;
    }

    /* Like "kill" in a real OS, this works from any live state.
       setProcessState saves the context first if it was RUNNING. */
    setProcessState(p, TERMINATED);

    printf("Process %d (%s) has been terminated.\n", pid, p->name);
    return 1;
}
