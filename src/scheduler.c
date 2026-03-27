#include <stdio.h>
#include <string.h>
#include "../include/openos.h"

// Global Agent Table
agent_process_t agent_table[MAX_AGENTS];
int agent_count = 0;
uint32_t next_pid = 1;

// Simple Run Queue
agent_process_t* run_queue[MAX_AGENTS];
int rq_head = 0;
int rq_tail = 0;
int rq_count = 0;

void scheduler_init(void) {
    printf("[Scheduler] Initializing Cognitive Kernel Scheduler...\n");
    agent_count = 0;
    rq_head = 0;
    rq_tail = 0;
    rq_count = 0;
    next_pid = 1;
}

agent_process_t* create_agent(const char* name, int priority) {
    if (agent_count >= MAX_AGENTS) {
        printf("[Scheduler] Error: Max agents reached.\n");
        return NULL;
    }

    agent_process_t* new_agent = &agent_table[agent_count++];
    new_agent->pid = next_pid++;
    strncpy(new_agent->name, name, sizeof(new_agent->name) - 1);
    new_agent->name[sizeof(new_agent->name) - 1] = '\0';
    new_agent->state = AGENT_CREATED;
    new_agent->priority = priority;
    new_agent->timeslice = 5; // Default time slice
    new_agent->is_swapped = false;
    memset(new_agent->memory_context, 0, sizeof(new_agent->memory_context));

    // Initialize IPC mailbox
    ipc_init_queue(&new_agent->mbox);

    printf("[Scheduler] Created agent '%s' with PID %u.\n", new_agent->name, new_agent->pid);
    return new_agent;
}

void enqueue_agent(agent_process_t* agent) {
    if (rq_count >= MAX_AGENTS) {
        printf("[Scheduler] Error: Run queue is full.\n");
        return;
    }
    run_queue[rq_tail] = agent;
    rq_tail = (rq_tail + 1) % MAX_AGENTS;
    rq_count++;
    agent->state = AGENT_WAITING;
    printf("[Scheduler] Enqueued agent '%s' (PID %u) for execution.\n", agent->name, agent->pid);
}

agent_process_t* dequeue_agent(void) {
    if (rq_count == 0) return NULL;

    agent_process_t* agent = run_queue[rq_head];
    rq_head = (rq_head + 1) % MAX_AGENTS;
    rq_count--;
    return agent;
}

void schedule(void) {
    printf("[Scheduler] Starting main scheduling loop...\n");

    while (rq_count > 0) {
        agent_process_t* current_agent = dequeue_agent();

        if (!current_agent) break;

        // Restore context if swapped
        if (current_agent->is_swapped) {
            restore_agent_context(current_agent);
        }

        current_agent->state = AGENT_RUNNING;
        printf("[CPU] Running agent '%s' (PID %u). Timeslice remaining: %d\n",
               current_agent->name, current_agent->pid, current_agent->timeslice);

        // Simulate agent processing
        agent_message_t msg;
        if (receive_message(current_agent, &msg)) {
            printf("[Agent '%s'] Received message from PID %u: '%s'\n",
                   current_agent->name, msg.sender_id, msg.content);
        }

        // Simulate time passing (round-robin)
        current_agent->timeslice--;

        // Determine if agent needs to be preempted
        if (current_agent->timeslice > 0) {
            // Still has time, put back in run queue
            printf("[CPU] Preempting agent '%s' (timeslice %d). Saving context...\n", current_agent->name, current_agent->timeslice);
            save_agent_context(current_agent);
            enqueue_agent(current_agent);
        } else {
            // Agent has finished its timeslice (simulating termination for this prototype)
            current_agent->state = AGENT_TERMINATED;
            printf("[Scheduler] Agent '%s' has finished execution and is terminated.\n", current_agent->name);
        }
    }

    printf("[Scheduler] No more runnable agents. Going idle.\n");
}
