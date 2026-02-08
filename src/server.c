#include "common.h"
#include "protocol.h"

int main() {
    signal(SIGINT, SIG_DFL);

    struct addrinfo hints, *res;
    int server_fd, client_fd;

    memset(&hints, 0, sizeof hints);
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;

    getaddrinfo(NULL, PORT, &hints, &res);

    server_fd = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
    bind(server_fd, res->ai_addr, res->ai_addrlen);
    listen(server_fd, 1);

    LOG("Server listening on port %s", PORT);
    client_fd = accept(server_fd, NULL, NULL);
    LOG("Client connected");

    fd_set readfds;
    chat_msg_t msg;

    while (1) {
        FD_ZERO(&readfds);
        FD_SET(STDIN_FILENO, &readfds);
        FD_SET(client_fd, &readfds);

        select(client_fd + 1, &readfds, NULL, NULL, NULL);

        if (FD_ISSET(STDIN_FILENO, &readfds)) {
            fgets(msg.payload, MAX_PAYLOAD, stdin);
            msg.length = strlen(msg.payload);
            msg.type = MSG_TEXT;
            send_message(client_fd, &msg);
        }

        if (FD_ISSET(client_fd, &readfds)) {
            if (recv_message(client_fd, &msg) < 0) {
                LOG("Client disconnected");
                break;
            }
            printf("Client: %s", msg.payload);
        }
    }

    close(client_fd);
    close(server_fd);
    freeaddrinfo(res);
    return 0;
}

