#include <stdio.h>
#include <errno.h>
#include "init.h"
#include "../keys/keys.h"

#ifdef _WIN32
  #include <direct.h>
  #define MAKE_DIR(path) _mkdir(path)
#else
  #include <sys/stat.h>
  #include <sys/types.h>
  #define MAKE_DIR(path) mkdir(path, 0755)
#endif

int init_dir(void) {
    if (MAKE_DIR(".crypts") == 0) {
        printf("Initialized Crypts repository in .crypts/\n");
        return 0;
    }

    if (errno == EEXIST) {
        fprintf(stderr, "Error: .crypts/ already exists in this folder.\n");
    } else {
        perror("Failed to create .crypts/");
    }
    return 1;
}

int fill_dir(void) {
    FILE *file = fopen(".crypts/HEAD", "w");
    if (file == NULL) {
        fprintf(stderr, "Error: Couldn't create HEAD file\n");
        return 1;
    }
    fputs("main.key\n", file);
    fclose(file);

    file = fopen(".crypts/Status", "w");
    if (file == NULL) {
        fprintf(stderr, "Error: Couldn't create Status file\n");
        return 1;
    }
    fclose(file);

    file = fopen(".crypts/Exclude", "w");
    if (file == NULL) {
        fprintf(stderr, "Error: Couldn't create Exclude file\n");
        return 1;
    }
    fclose(file);

    file = fopen(".crypts/Blockedlist", "w");
    if (file == NULL) {
        fprintf(stderr, "Error: Couldn't create Blockedlist file\n");
        return 1;
    }
    fclose(file);

    if (MAKE_DIR(".crypts/Keys") != 0) {
        if (errno == EEXIST) {
            fprintf(stderr, "Error: 'Keys' already exists in .crypts/\n");
        } else {
            perror("Failed to create 'Keys' in .crypts/");
        }
        return 1;
    }

    if (generate_and_save_key(".crypts/Keys/main.key") != 0) {
        fprintf(stderr, "Error: Failed to generate and save main.key\n");
        return 1;
    }

    return 0;
}