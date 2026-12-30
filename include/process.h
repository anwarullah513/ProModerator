#ifndef PROCESS_H
#define PROCESS_H

#include "pcb.h"

#define MAX_PROCESSES 100
#define NAME_LENGTH 50

/* A process is a name plus its PCB. The state lives only in the PCB,
   so the "process state" and "PCB state" can never disagree. */
typedef struct {
    char name[NAME_LENGTH];
    PCB pcb;
} Process;

/* The single process table and counter (defined in process.c). */
extern Process processes[MAX_PROCESSES];
extern int processCount;

void createProcess(void);
void displayAllProcesses(void);

/* Return the process with this PID, or NULL if there is none. */
Process *findProcess(int pid);

/* Safe keyboard input. readLine drops anything that does not fit.
   readInt repeats the prompt until a whole number is entered.
   Both exit the program if input ends (Ctrl+D). */
void readLine(const char *prompt, char *buffer, int size);
int readInt(const char *prompt);

#endif
