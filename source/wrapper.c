#include <stdio.h>
#include <sodium.h>
#include "parser.c"

int main(int argc, char *argv[]) {
    if (sodium_init() < 0) {
        fprintf(stderr, "Error: Failed to initialize libsodium.\n");
        return 1;
    }

    return match_cmds(argc, argv);
}