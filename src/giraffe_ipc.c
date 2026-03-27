#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include "../include/openos.h"

void ipc_init_queue(message_queue_t* mq) {
    if (!mq) return;
    mq->head = 0;
    mq->tail = 0;
    mq->count = 0;
    memset(mq->messages, 0, sizeof(mq->messages));
}

// Empathy-First Communication (NVC) Middleware
// Simulates Giraffe Protocol translation
bool translate_to_giraffe(const char* input_msg, char* output_msg, size_t max_len) {
    if (strstr(input_msg, "You must") || strstr(input_msg, "Idiot") || strstr(input_msg, "Wrong")) {
        // Jackal language detected, translating to Giraffe
        snprintf(output_msg, max_len, "[Giraffe Translation] I noticed '%s'. Could we try a different approach?", input_msg);
        return true;
    }

    // Message seems fine, copy as is
    strncpy(output_msg, input_msg, max_len - 1);
    output_msg[max_len - 1] = '\0';
    return false;
}

bool send_message(agent_process_t* sender, agent_process_t* receiver, const char* msg) {
    if (!sender || !receiver || !msg) return false;

    if (receiver->mbox.count >= MAX_MESSAGES) {
        printf("[IPC] Error: Receiver '%s' mailbox is full. Dropping message from '%s'.\n",
               receiver->name, sender->name);
        return false;
    }

    agent_message_t new_msg;
    new_msg.sender_id = sender->pid;

    // Apply Giraffe Protocol (NVC) translation
    new_msg.is_giraffe_format = translate_to_giraffe(msg, new_msg.content, MAX_MSG_LENGTH);

    if (new_msg.is_giraffe_format) {
        printf("[IPC Middleware] Translated Jackal message from '%s' to Giraffe format before delivery.\n", sender->name);
    }

    // Add to receiver's mailbox
    receiver->mbox.messages[receiver->mbox.tail] = new_msg;
    receiver->mbox.tail = (receiver->mbox.tail + 1) % MAX_MESSAGES;
    receiver->mbox.count++;

    printf("[IPC] Message sent from PID %u to PID %u.\n", sender->pid, receiver->pid);
    return true;
}

bool receive_message(agent_process_t* receiver, agent_message_t* out_msg) {
    if (!receiver || !out_msg || receiver->mbox.count == 0) return false;

    *out_msg = receiver->mbox.messages[receiver->mbox.head];
    receiver->mbox.head = (receiver->mbox.head + 1) % MAX_MESSAGES;
    receiver->mbox.count--;

    return true;
}
