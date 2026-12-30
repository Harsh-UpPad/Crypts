#include <stdio.h>
#include "help.h"

int help(void) {
    printf(
        "crypts help - Show available commands\n"
        "crypts init - Initializes the folder and creates .crypts/.\n"
        "crypts key <name> - Generates a new key in .crypts/Keys/.\n"
        "crypts switch <name> - Switches the active key in .crypts/HEAD.\n"
    );
    return 0;
}