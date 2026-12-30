#ifndef KEYS_H
#define KEYS_H

#include <../libsodium/include/sodium.h>

#define KEY_LEN crypto_secretstream_xchacha20poly1305_KEYBYTES

int new_key(const char *name);
int switch_key(const char *name);
int generate_and_save_key(const char *key_path);
int load_key(const char *key_path, unsigned char key[KEY_LEN]);

#endif