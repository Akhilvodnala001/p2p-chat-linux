#include "common.h"

void handle_sigint(int sig) {
    (void)sig;
    LOG("Caught SIGINT, exiting gracefully");
    exit(0);
}

