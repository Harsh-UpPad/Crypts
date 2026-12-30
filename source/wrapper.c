#include <stdio.h>
#include <string.h>
#include <../libsodium/include/sodium.h>
#include "functions/help/help.h"
#include "functions/init/init.h"
#include "functions/keys/keys.h"

int match_cmds(int argc, char *argv[]) {
    if (argc < 2) {
        return help();
    }

    if (strcmp(argv[1], "help") == 0) {
        if (argc != 2) {
            fprintf(stderr, "Usage: crypts help\n");
            return 1;
        }
        return help();
    }
    else if (strcmp(argv[1], "init") == 0) {
        if (argc != 2) {
            fprintf(stderr, "Usage: crypts init\n");
            return 1;
        }
        return (init_dir() == 0) ? fill_dir() : 1;
    }
    else if (strcmp(argv[1], "key") == 0) {
        if (argc != 3) {
            fprintf(stderr, "Usage: crypts key <name>\n");
            return 1;
        }
        return new_key(argv[2]);
    }
    else if (strcmp(argv[1], "switch") == 0) {
        if (argc != 3) {
            fprintf(stderr, "Usage: crypts switch <name>\n");
            return 1;
        }
        return switch_key(argv[2]);
    }

    fprintf(stderr, "Error: Unknown command '%s'\n", argv[1]);
    return 1;
}

int main(int argc, char *argv[]) {
    if (sodium_init() < 0) {
        fprintf(stderr, "Error: Failed to initialize libsodium.\n");
        return 1;
    }

    return match_cmds(argc, argv);
}