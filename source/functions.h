#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <stdbool.h>
#include <stddef.h>

bool repo_exists(void);
bool valid_key_id(const char *s);
bool format_key_filename(const char *name, char *out, size_t out_size);
bool string_in_list(const char *target, const char *list[], size_t count);
const char **get_files(const char *folder, size_t *out_count);
void free_file_list(const char **files, size_t count);

#endif