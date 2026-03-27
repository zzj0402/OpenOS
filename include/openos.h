#ifndef OPENOS_H
#define OPENOS_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

#define MAX_AGENTS 64
#define MAX_MSG_LENGTH 256
#define MAX_MESSAGES 16

// Agent process states
typedef enum {
    AGENT_CREATED,
    AGENT_RUNNING,
    AGENT_WAITING,
    AGENT_SLEEPING,
    AGENT_TERMINATED
} agent_state_t;

// Inter-process communication message
typedef struct {
    uint32_t sender_id;
    char content[MAX_MSG_LENGTH];
    bool is_giraffe_format;
} agent_message_t;

// Message queue for IPC
typedef struct {
    agent_message_t messages[MAX_MESSAGES];
    int head;
    int tail;
    int count;
} message_queue_t;

// Agent process control block (similar to task_struct in Linux)
typedef struct {
    uint32_t pid;
    char name[32];
    agent_state_t state;

    // Context/Memory Management
    char memory_context[1024]; // Simplified "memory" for the agent
    bool is_swapped;

    // Communication
    message_queue_t mbox;

    // Scheduling metrics
    int timeslice;
    int priority;
} agent_process_t;

// Function prototypes

// Scheduler (scheduler.c)
void scheduler_init(void);
agent_process_t* create_agent(const char* name, int priority);
void enqueue_agent(agent_process_t* agent);
void schedule(void);

// Memory Management (memory.c)
void save_agent_context(agent_process_t* agent);
void restore_agent_context(agent_process_t* agent);

// Giraffe IPC (giraffe_ipc.c)
void ipc_init_queue(message_queue_t* mq);
bool send_message(agent_process_t* sender, agent_process_t* receiver, const char* msg);
bool receive_message(agent_process_t* receiver, agent_message_t* out_msg);

#endif // OPENOS_H
