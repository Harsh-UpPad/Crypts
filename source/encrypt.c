#include <sodium.h>
#include <stdio.h>
#include "encrypt.h"

#define KEY_LEN crypto_secretstream_xchacha20poly1305_KEYBYTES

int generate_and_save_key(const char *key_path) {
    unsigned char key[KEY_LEN];
    crypto_secretstream_xchacha20poly1305_keygen(key);

    FILE *fp = fopen(key_path, "wb");
    if (!fp) {
        sodium_memzero(key, sizeof key);
        return -1;
    }

    size_t written = fwrite(key, 1, sizeof key, fp);
    fclose(fp);
    sodium_memzero(key, sizeof key);

    return (written == sizeof key) ? 0 : -1;
}

int load_key(const char *key_path, unsigned char key[KEY_LEN]) {
    FILE *fp = fopen(key_path, "rb");
    if (!fp) return -1;

    size_t read = fread(key, 1, KEY_LEN, fp);
    fclose(fp);

    return (read == KEY_LEN) ? 0 : -1;
}
