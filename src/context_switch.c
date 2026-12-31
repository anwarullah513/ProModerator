#include <stdio.h>
#include "context_switch.h"
#include "process.h"
#include "state.h"

/* The simulated CPU. It only holds meaningful values while a process is
   RUNNING; every restore overwrites it completely. */
typedef struct {
    int programCounter;
    int registers[NUM_REGISTERS];
} CPU;

static CPU cpu;

static void printContext(int programCounter, const int registers[])
{
    int i;

    printf("  PC=%d", programCounter);
    for (i = 0; i < NUM_REGISTERS; i++) {
        printf("  R%d=%d", i, registers[i]);
    }
    printf("\n");
}

void simulateExecution(const PCB *pcb)
{
    int i;

    /* Made-up but predictable changes, different for each process. */
    cpu.programCounter += 4;
    for (i = 0; i < NUM_REGISTERS; i++) {
        cpu.registers[i] += pcb->pid * 10 + i;
    }
    printf("\n[CPU] PID %d executed some instructions:\n", pcb->pid);
    printContext(cpu.programCounter, cpu.registers);
}

void saveContext(PCB *pcb)
{
    int i;

    pcb->programCounter = cpu.programCounter;
    for (i = 0; i < NUM_REGISTERS; i++) {
        pcb->registers[i] = cpu.registers[i];
    }
    printf("[SAVE] CPU -> PCB of PID %d:\n", pcb->pid);
    printContext(pcb->programCounter, pcb->registers);
}

void restoreContext(const PCB *pcb)
{
    int i;

    cpu.programCounter = pcb->programCounter;
    for (i = 0; i < NUM_REGISTERS; i++) {
        cpu.registers[i] = pcb->registers[i];
    }
    printf("\n[RESTORE] PCB of PID %d -> CPU:\n", pcb->pid);
    printContext(cpu.programCounter, cpu.registers);
}

<<<<<<< HEAD
=======
void updateCPURegister(void)
{
    Process *running = findRunningProcess();
    int index;

    if (running == NULL) {
        printf("Error: no process is RUNNING (CPU is idle).\n");
        return;
    }

    printf("CPU registers of PID %d (%s):\n",
           running->pcb.pid, running->name);
    printContext(cpu.programCounter, cpu.registers);

    index = readInt("Enter register number (0-3): ");
    if (index < 0 || index >= NUM_REGISTERS) {
        printf("Error: invalid register number.\n");
        return;
    }
    cpu.registers[index] = readInt("Enter new value: ");

    printf("R%d updated:\n", index);
    printContext(cpu.programCounter, cpu.registers);
    printf("The PCB is updated when this process leaves the CPU.\n");
}

>>>>>>> origin/master
/* List READY processes and return how many there are. */
static int listReadyProcesses(void)
{
    int i;
    int count = 0;

    for (i = 0; i < processCount; i++) {
        if (processes[i].pcb.state == READY) {
            if (count == 0) {
                printf("\nREADY processes:\n");
            }
            printf("  PID %d  %s  (priority %d)\n", processes[i].pcb.pid,
                   processes[i].name, processes[i].pcb.priority);
            count++;
        }
    }
    return count;
}

void performContextSwitch(void)
{
    Process *oldProcess = findRunningProcess();
    Process *newProcess;
    int pid;

    if (oldProcess != NULL) {
        printf("Currently RUNNING: PID %d (%s)\n",
               oldProcess->pcb.pid, oldProcess->name);
    } else {
        printf("No process is RUNNING (CPU is idle).\n");
    }

    if (listReadyProcesses() == 0) {
        printf("No READY process available. Context switch not performed.\n");
        return;
    }

    /* Check the choice BEFORE touching the running process. */
    pid = readInt("Enter PID to switch to: ");
    newProcess = findProcess(pid);
    if (newProcess == NULL) {
        printf("Error: no process with PID %d.\n", pid);
        return;
    }
    if (newProcess->pcb.state != READY) {
        printf("Error: PID %d is %s, not READY.\n",
               pid, getStateName(newProcess->pcb.state));
        return;
    }

    printf("\n========== CONTEXT SWITCH ==========\n");
    if (oldProcess != NULL) {
        setProcessState(oldProcess, READY);     /* save */
    }
    setProcessState(newProcess, RUNNING);       /* restore */

    printf("\n");
    if (oldProcess != NULL) {
        printf("Old process: PID %d (%s): RUNNING -> READY\n",
               oldProcess->pcb.pid, oldProcess->name);
    } else {
        printf("Old process: none\n");
    }
    printf("New process: PID %d (%s): READY -> RUNNING\n",
           newProcess->pcb.pid, newProcess->name);
    printf("====================================\n");
}
