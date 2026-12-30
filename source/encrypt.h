#ifndef ENCRYPT_H
#define ENCRYPT_H

#include <sodium.h>

#define KEY_LEN crypto_secretstream_xchacha20poly1305_KEYBYTES

int generate_and_save_key(const char *key_path);
int load_key(const char *key_path, unsigned char key[KEY_LEN]);

#endif