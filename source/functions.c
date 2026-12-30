#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <errno.h>
#include <dirent.h>
#include "functions.h"
#include "encrypt.h"

#ifdef _WIN32
  #include <direct.h>
  #define MAKE_DIR(path) _mkdir(path)
#else
  #include <sys/stat.h>
  #include <sys/types.h>
  #define MAKE_DIR(path) mkdir(path, 0755)
#endif

// Helper functions
bool string_in_list(const char *target, const char *list[], size_t count) {
    if (!list) return false;
    for (size_t i = 0; i < count; i++) {
        if (strcmp(list[i], target) == 0) {
            return true;
        }
    }
    return false;
}

const char **get_files(const char *folder, size_t *out_count) {
    *out_count = 0;
    DIR *dir = opendir(folder);
    if (!dir) return NULL;

    const char **files = NULL;
    size_t count = 0;
    struct dirent *entry;

    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }

        const char **temp = realloc(files, (count + 1) * sizeof(const char *));
        if (!temp) break;

        files = temp;
        files[count] = strdup(entry->d_name);
        count++;
    }

    closedir(dir);
    *out_count = count;
    return files;
}

static void free_file_list(const char **files, size_t count) {
    if (!files) return;
    for (size_t i = 0; i < count; i++) {
        free((void *)files[i]);
    }
    free(files);
}

int help(void) {
    printf(
        "crypts help - help\n"
        "crypts init - Initializes the folder and creates .crypts/.\n"
        "crypts key <name> - Generates a new key in .crypts/Keys/.\n"
        "crypts switch <name> - Switches the active key in .crypts/HEAD.\n"
    );
    return 0;
}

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
    FILE *file = fopen(".crypts/HEAD", "a");
    if (file == NULL) {
        fprintf(stderr, "Error: Couldn't create HEAD file\n");
        return 1;
    }
    fputs("main.key\n", file);
    fclose(file);

    file = fopen(".crypts/Status", "a");
    if (file == NULL) {
        fprintf(stderr, "Error: Couldn't create Status file\n");
        return 1;
    }
    fclose(file);

    file = fopen(".crypts/Exclude", "a");
    if (file == NULL) {
        fprintf(stderr, "Error: Couldn't create Exclude file\n");
        return 1;
    }
    fclose(file);

    file = fopen(".crypts/Blockedlist", "a");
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

    if (sodium_init() < 0) {
        fprintf(stderr, "Error: Failed to initialize libsodium.\n");
        return 1;
    }
    if (generate_and_save_key(".crypts/Keys/main.key") != 0) {
        fprintf(stderr, "Error: Failed to generate and save main.key\n");
        return 1;
    }

    return 0;
}

int new_key(const char *name) {
    if (sodium_init() < 0) {
        fprintf(stderr, "Error: Failed to initialize libsodium.\n");
        return 1;
    }

    char key_path[512];
    snprintf(key_path, sizeof key_path, ".crypts/Keys/%s.key", name);

    if (generate_and_save_key(key_path) != 0) {
        fprintf(stderr, "Error: Failed to generate and save %s.key\n", name);
        return 1;
    }

    printf("Generated key: %s.key\n", name);
    return 0;
}

int switch_key(const char *name) {
    // Format target filename so both "backup" and "backup.key" work
    char target_file[256];
    size_t len = strlen(name);
    if (len > 4 && strcmp(name + len - 4, ".key") == 0) {
        snprintf(target_file, sizeof target_file, "%s", name);
    } else {
        snprintf(target_file, sizeof target_file, "%s.key", name);
    }

    size_t file_count = 0;
    const char **var = get_files(".crypts/Keys", &file_count);

    // Check if the key exists before freeing var
    bool found = string_in_list(target_file, var, file_count);
    free_file_list(var, file_count);

    if (!found) {
        fprintf(stderr, "Error: '%s' is not a key in .crypts/Keys/\n", target_file);
        return 1;
    }

    FILE *file = fopen(".crypts/HEAD", "w");
    if (file == NULL) {
        fprintf(stderr, "Error: Couldn't change HEAD file\n");
        return 1;
    }

    fprintf(file, "%s\n", target_file);
    fclose(file);

    printf("Switched active key to %s\n", target_file);
    return 0;
}