#include "common.h"
#include "protocol.h"

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <server_ip>\n", argv[0]);
        exit(1);
    }

    struct addrinfo hints, *res;
    int sockfd;

    memset(&hints, 0, sizeof hints);
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;

    getaddrinfo(argv[1], PORT, &hints, &res);

    sockfd = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
    connect(sockfd, res->ai_addr, res->ai_addrlen);

    LOG("Connected to server");

    fd_set readfds;
    chat_msg_t msg;

    while (1) {
        FD_ZERO(&readfds);
        FD_SET(STDIN_FILENO, &readfds);
        FD_SET(sockfd, &readfds);

        select(sockfd + 1, &readfds, NULL, NULL, NULL);

        if (FD_ISSET(STDIN_FILENO, &readfds)) {
            fgets(msg.payload, MAX_PAYLOAD, stdin);
            msg.length = strlen(msg.payload);
            msg.type = MSG_TEXT;
            send_message(sockfd, &msg);
        }

        if (FD_ISSET(sockfd, &readfds)) {
            if (recv_message(sockfd, &msg) < 0) {
                LOG("Server disconnected");
                break;
            }
            printf("Server: %s", msg.payload);
        }
    }

    close(sockfd);
    freeaddrinfo(res);
    return 0;
}

