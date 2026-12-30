#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <stdbool.h>
#include <stddef.h>

// Helper functions
bool string_in_list(const char *target, const char *list[], size_t count);
const char **get_files(const char *folder, size_t *out_count);

// CLI commands
int help(void);
int init_dir(void);
int fill_dir(void);
int new_key(const char *name);
int switch_key(const char *name);

#endif