#include <stdio.h>
#include "process.h"
#include "state.h"
#include "context_switch.h"
#include "process_control.h"

static void showMenu(void)
{
    printf("\n=================================\n");
    printf("          PROCESS MANAGER\n");
    printf("=================================\n\n");
    printf("1. Create Process\n");
    printf("2. View All Processes\n");
    printf("3. View Process PCB\n");
    printf("4. Change Process State\n");
    printf("5. Perform Context Switch\n");
    printf("6. Terminate Process\n");
<<<<<<< HEAD
    printf("7. Exit\n");
=======
    printf("7. Update CPU Registers\n");
    printf("8. Exit\n");
>>>>>>> origin/master
    printf("\n=================================\n");
}

int main(void)
{
    int choice;

    do {
        showMenu();
        choice = readInt("Enter your choice: ");

        switch (choice) {
        case 1:
            createProcess();
            break;
        case 2:
            displayAllProcesses();
            break;
        case 3:
            displayProcessPCB(readInt("Enter PID: "));
            break;
        case 4:
            changeProcessState();
            break;
        case 5:
            performContextSwitch();
            break;
        case 6:
            terminateProcess(readInt("Enter PID: "));
            break;
        case 7:
<<<<<<< HEAD
            printf("Goodbye!\n");
            break;
        default:
            printf("Invalid choice. Please enter 1 to 7.\n");
            break;
        }
    } while (choice != 7);
=======
            updateCPURegister();
            break;
        case 8:
            printf("Goodbye!\n");
            break;
        default:
            printf("Invalid choice. Please enter 1 to 8.\n");
            break;
        }
    } while (choice != 8);
>>>>>>> origin/master

    return 0;
}
