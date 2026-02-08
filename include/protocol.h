#ifndef PROTOCOL_H
#define PROTOCOL_H

#include <stdint.h>

typedef enum {
    MSG_TEXT = 1,
    MSG_EXIT = 2
} msg_type_t;

typedef struct {
    uint32_t type;
    uint32_t length;
    char payload[512];
} chat_msg_t;

int send_message(int sockfd, chat_msg_t *msg);
int recv_message(int sockfd, chat_msg_t *msg);

#endif

