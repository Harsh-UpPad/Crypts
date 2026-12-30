#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <errno.h>
#include <dirent.h>
#include <sys/stat.h>
#include "functions.h"

// CLI cmds
#include "functions/help/help.h"
#include "functions/init/init.h"
#include "functions/keys/keys.h"

#ifdef _WIN32
  #include <direct.h>
  #define MAKE_DIR(path) _mkdir(path)
#else
  #include <sys/types.h>
  #define MAKE_DIR(path) mkdir(path, 0755)
#endif

// Helper functions

 void free_file_list(const char **files, size_t count) {
    if (!files) return;
    for (size_t i = 0; i < count; i++) {
        free((void *)files[i]);
    }
    free(files);
}

 bool valid_key_id(const char *s) {
    if (!s || !*s || strstr(s, "..")) return false;
    for (const char *p = s; *p; p++) {
        if (*p == '/' || *p == '\\' || (unsigned char)*p < 32) return false;
    }
    return true;
}

 bool format_key_filename(const char *name, char *out, size_t out_size) {
    if (!valid_key_id(name)) return false;

    size_t len = strlen(name);
    int written;
    if (len > 4 && strcmp(name + len - 4, ".key") == 0) {
        if (len == 4) return false; // Reject bare ".key"
        written = snprintf(out, out_size, "%s", name);
    } else {
        written = snprintf(out, out_size, "%s.key", name);
    }

    return written > 0 && (size_t)written < out_size;
}

 bool repo_exists(void) {
    struct stat st;
    return stat(".crypts", &st) == 0 && S_ISDIR(st.st_mode);
}

bool string_in_list(const char *target, const char *list[], size_t count) {
    if (!target || !list) return false;
    for (size_t i = 0; i < count; i++) {
        if (list[i] && strcmp(list[i], target) == 0) {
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

        char *copy = strdup(entry->d_name);
        if (!copy) {
            free_file_list(files, count);
            closedir(dir);
            return NULL;
        }

        const char **temp = realloc(files, (count + 1) * sizeof(const char *));
        if (!temp) {
            free(copy);
            free_file_list(files, count);
            closedir(dir);
            return NULL;
        }

        files = temp;
        files[count] = copy;
        count++;
    }

    closedir(dir);
    *out_count = count;
    return files;
}