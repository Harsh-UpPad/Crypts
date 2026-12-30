# Crypts
A VCS focused on encryption

# Compile command
`gcc -Wall -Wextra -Wpedantic source/wrapper.c source/functions.c source/functions/help/help.c source/functions/init/init.c source/functions/keys/keys.c -Isource -Ilibsodium -Llibsodium -lsodium -o crypts.exe`