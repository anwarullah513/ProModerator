#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include "process.h"
#include "state.h"

Process processes[MAX_PROCESSES];
int processCount = 0;

static int nextPID = 1;

void readLine(const char *prompt, char *buffer, int size)
{
    size_t length;
    int ch;

    printf("%s", prompt);
    fflush(stdout);

    if (fgets(buffer, size, stdin) == NULL) {
        printf("\nInput ended. Exiting.\n");
        exit(0);
    }

    length = strlen(buffer);
    if (length > 0 && buffer[length - 1] == '\n') {
        buffer[length - 1] = '\0';
    } else {
        /* The line was too long: throw away the rest of it. */
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
    }
}

int readInt(const char *prompt)
{
    char buffer[64];
    char *end;
    long value;

    while (1) {
        readLine(prompt, buffer, sizeof(buffer));

        errno = 0;
        value = strtol(buffer, &end, 10);

        /* Allow trailing spaces, but nothing else after the number. */
        if (end != buffer) {
            while (*end == ' ' || *end == '\t' || *end == '\r') {
                end++;
            }
            if (*end == '\0' && errno == 0 &&
                value >= INT_MIN && value <= INT_MAX) {
                return (int)value;
            }
        }
        printf("Invalid input. Please enter a whole number.\n");
    }
}

Process *findProcess(int pid)
{
    int i;

    for (i = 0; i < processCount; i++) {
        if (processes[i].pcb.pid == pid) {
            return &processes[i];
        }
    }
    return NULL;
}

void createProcess(void)
{
    Process *p;
    char name[NAME_LENGTH];
    int priority;

    if (processCount >= MAX_PROCESSES) {
        printf("Error: process limit (%d) reached.\n", MAX_PROCESSES);
        return;
    }

    do {
        readLine("Enter process name: ", name, sizeof(name));
        /* A name must contain something other than spaces. */
        if (strspn(name, " \t\r") == strlen(name)) {
            printf("Name cannot be empty.\n");
        }
    } while (strspn(name, " \t\r") == strlen(name));

    do {
        priority = readInt("Enter process priority (0 or more): ");
        if (priority < 0) {
            printf("Priority cannot be negative.\n");
        }
    } while (priority < 0);

    p = &processes[processCount];
    strcpy(p->name, name);
    initializePCB(&p->pcb, nextPID++, priority);
    processCount++;

    printf("\nProcess created successfully!\n");
    printf("Assigned PID: %d (state: %s)\n",
           p->pcb.pid, getStateName(p->pcb.state));
}

void displayAllProcesses(void)
{
    int i;

    if (processCount == 0) {
        printf("No processes available.\n");
        return;
    }

    printf("\n%-5s %-20s %-10s %s\n", "PID", "Name", "Priority", "State");
    printf("------------------------------------------------\n");

    for (i = 0; i < processCount; i++) {
        printf("%-5d %-20s %-10d %s\n",
               processes[i].pcb.pid,
               processes[i].name,
               processes[i].pcb.priority,
               getStateName(processes[i].pcb.state));
    }
}
