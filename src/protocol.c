#include "common.h"
#include "protocol.h"

static int send_all(int sockfd, const void *buf, size_t len) {
    size_t total = 0;
    const char *ptr = buf;

    while (total < len) {
        ssize_t n = send(sockfd, ptr + total, len - total, 0);
        if (n <= 0) return -1;
        total += n;
    }
    return 0;
}

static int recv_all(int sockfd, void *buf, size_t len) {
    size_t total = 0;
    char *ptr = buf;

    while (total < len) {
        ssize_t n = recv(sockfd, ptr + total, len - total, 0);
        if (n <= 0) return -1;
        total += n;
    }
    return 0;
}

int send_message(int sockfd, chat_msg_t *msg) {
    msg->type = htonl(msg->type);
    msg->length = htonl(msg->length);

    if (send_all(sockfd, msg, sizeof(uint32_t) * 2 + ntohl(msg->length)) < 0)
        return -1;

    msg->type = ntohl(msg->type);
    msg->length = ntohl(msg->length);
    return 0;
}

int recv_message(int sockfd, chat_msg_t *msg) {
    if (recv_all(sockfd, msg, sizeof(uint32_t) * 2) < 0)
        return -1;

    msg->type = ntohl(msg->type);
    msg->length = ntohl(msg->length);

    if (msg->length > 0) {
        if (recv_all(sockfd, msg->payload, msg->length) < 0)
            return -1;
        msg->payload[msg->length] = '\0';
    }
    return 0;
}

