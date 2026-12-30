#include <stdio.h>
#include <stdbool.h>
#include <../libsodium/include/sodium.h>
#include "keys.h"
#include "../../functions.h"

int new_key(const char *name) {
    if (!repo_exists()) {
        fprintf(stderr, "Error: Not a Crypts repository (run 'crypts init' first).\n");
        return 1;
    }

    char target_file[256];
    if (!format_key_filename(name, target_file, sizeof target_file)) {
        fprintf(stderr, "Error: Invalid key name '%s'.\n", name);
        return 1;
    }

    char key_path[512];
    int written = snprintf(key_path, sizeof key_path, ".crypts/Keys/%s", target_file);
    if (written < 0 || (size_t)written >= sizeof key_path) {
        fprintf(stderr, "Error: Key path is too long.\n");
        return 1;
    }

    // Prevent silently overwriting an existing key
    FILE *existing = fopen(key_path, "rb");
    if (existing) {
        fclose(existing);
        fprintf(stderr, "Error: Key '%s' already exists.\n", target_file);
        return 1;
    }

    if (generate_and_save_key(key_path) != 0) {
        fprintf(stderr, "Error: Failed to generate and save %s\n", target_file);
        return 1;
    }

    printf("Generated key: %s\n", target_file);
    return 0;
}

int switch_key(const char *name) {
    if (!repo_exists()) {
        fprintf(stderr, "Error: Not a Crypts repository (run 'crypts init' first).\n");
        return 1;
    }

    char target_file[256];
    if (!format_key_filename(name, target_file, sizeof target_file)) {
        fprintf(stderr, "Error: Invalid key name '%s'.\n", name);
        return 1;
    }

    size_t file_count = 0;
    const char **keys = get_files(".crypts/Keys", &file_count);
    if (!keys) {
        fprintf(stderr, "Error: Could not read .crypts/Keys/.\n");
        return 1;
    }

    bool found = string_in_list(target_file, keys, file_count);
    free_file_list(keys, file_count);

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

int generate_and_save_key(const char *key_path) {
    if (!key_path) return -1;

    unsigned char key[KEY_LEN] = {0};
    crypto_secretstream_xchacha20poly1305_keygen(key);

    FILE *fp = fopen(key_path, "wb");
    if (!fp) {
        sodium_memzero(key, sizeof key);
        return -1;
    }

    size_t written = fwrite(key, 1, sizeof key, fp);
    int closed = fclose(fp);
    sodium_memzero(key, sizeof key);

    return (written == sizeof key && closed == 0) ? 0 : -1;
}

int load_key(const char *key_path, unsigned char key[KEY_LEN]) {
    if (!key) return -1;
    if (!key_path) {
        sodium_memzero(key, KEY_LEN);
        return -1;
    }

    FILE *fp = fopen(key_path, "rb");
    if (!fp) {
        sodium_memzero(key, KEY_LEN);
        return -1;
    }

    size_t read = fread(key, 1, KEY_LEN, fp);
    int extra = fgetc(fp);
    fclose(fp);

    if (read != KEY_LEN || extra != EOF) {
        sodium_memzero(key, KEY_LEN);
        return -1;
    }

    return 0;
}