#include <stdio.h>
#include <string.h>
#include "../include/openos.h"

// Context Memory Management
// Simulates sophisticated "swapping" of agent state (like context compression)

void save_agent_context(agent_process_t* agent) {
    if (!agent) return;

    printf("[Memory] Swapping out agent '%s' (PID %u) context...\n", agent->name, agent->pid);

    // Simulate compressing/saving context
    snprintf(agent->memory_context, sizeof(agent->memory_context),
             "State of agent %s at timeslice %d", agent->name, agent->timeslice);

    agent->is_swapped = true;
    agent->state = AGENT_WAITING;
}

void restore_agent_context(agent_process_t* agent) {
    if (!agent || !agent->is_swapped) return;

    printf("[Memory] Swapping in agent '%s' (PID %u) context...\n", agent->name, agent->pid);

    // Simulate decompressing/loading context
    if (strlen(agent->memory_context) > 0) {
        printf("[Memory] Restored state: '%s'\n", agent->memory_context);
    }

    agent->is_swapped = false;
    agent->state = AGENT_RUNNING;
}
