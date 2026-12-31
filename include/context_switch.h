#ifndef CONTEXT_SWITCH_H
#define CONTEXT_SWITCH_H

#include "pcb.h"

/* Pretend the running process executes: change the CPU's PC and registers. */
void simulateExecution(const PCB *pcb);

/* Copy the simulated CPU's PC and registers into the PCB. */
void saveContext(PCB *pcb);

/* Copy the PCB's PC and registers into the simulated CPU. */
void restoreContext(const PCB *pcb);

<<<<<<< HEAD
=======
/* Menu action: change one CPU register of the RUNNING process. */
void updateCPURegister(void);

>>>>>>> origin/master
/* Menu action: switch the CPU from the running process to a READY one. */
void performContextSwitch(void);

#endif
