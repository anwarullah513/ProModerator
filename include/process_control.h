#ifndef PROCESS_CONTROL_H
#define PROCESS_CONTROL_H

/* Terminate the process with this PID. Returns 1 on success, 0 on error.
   The entry stays in the table so it can still be viewed. */
int terminateProcess(int pid);

#endif
