#include <stdio.h>
#include <string.h>
#include "functions.c"

int match_cmds(int argc, char *argv[]) {
    if (argc > 1 && strcmp(argv[1], "help") == 0) {
        return help();
    }
    else if (argc > 1 && strcmp(argv[1], "init") == 0) {
        if (init_dir() == 0) {
            return fill_dir();
        }
        return 1;
    }
    else if (argc > 1 && strcmp(argv[1], "key") == 0) {
        if (argc == 3) {
            return new_key(argv[2]);
        } else {
            fprintf(stderr, "Usage: crypts key <name>\n");
            return 1;
        }
    }
    else if (argc > 1 && strcmp(argv[1], "switch") == 0) {
        if (argc == 3) {
            return switch_key(argv[2]);
        } else {
            fprintf(stderr, "Usage: crypts switch <name>\n");
            return 1;
        }
    }
    else {
        fprintf(stderr, "Error: No command to do\n");
        return 1;
    }
}