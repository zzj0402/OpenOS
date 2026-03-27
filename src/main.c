#include <stdio.h>
#include <stdlib.h>
#include "../include/openos.h"

int main(void) {
    printf("=========================================\n");
    printf("   OpenOS Prototype - Kernel Booting...  \n");
    printf("=========================================\n");

    // Initialize Subsystems
    scheduler_init();

    // Create Agent Processes (simulating user-space)
    agent_process_t* planner = create_agent("TaskPlanner", 10);
    agent_process_t* coder = create_agent("CodeGenerator", 5);
    agent_process_t* tester = create_agent("QA_Agent", 5);

    if (!planner || !coder || !tester) {
        printf("[Kernel Panic] Failed to create core agents.\n");
        return 1;
    }

    // Assign Timeslices (simulating process priority/demands)
    planner->timeslice = 3;
    coder->timeslice = 5;
    tester->timeslice = 2;

    // Simulate Inter-Process Communication (IPC)
    printf("\n--- Simulating IPC Traffic ---\n");
    send_message(planner, coder, "Please implement the new scheduler function.");

    // Simulate a "Jackal" message triggering the Giraffe Protocol
    send_message(tester, coder, "You must fix this! Wrong implementation.");

    // Enqueue processes into run queue
    enqueue_agent(planner);
    enqueue_agent(coder);
    enqueue_agent(tester);

    // Start Scheduling Loop
    printf("\n--- Handing over to Scheduler ---\n");
    schedule();

    printf("\n=========================================\n");
    printf("   System Shutdown Complete. Goodbye!    \n");
    printf("=========================================\n");

    return 0;
}
