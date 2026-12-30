include <"stdio.h">

void print_help(void) {
    printf("Usage: crypts <command> [target] [flags]\n\n");
    printf("Commands:\n");
    printf("  init        Initializes the folder and creates .crypts/\n");
    printf("  status      Shows file status (U=uncrypted, E=encrypted, X=excluded, B=blocked)\n");
    printf("  key         Generates/manages plain-text .key files\n");
    printf("  compress    Lossless compression + encryption pipeline\n");
    printf("  shield      Encrypts a single targeted file\n");
    printf("  bank        Encrypts and seals the entire workspace\n");
    printf("  exclude     Keeps specific files out of crypts bank\n");
    printf("  block       Revokes and blocks a specific <key>\n");
    printf("  send        Pushes encrypted vaults over\n");
    printf("  out         Detaches .crypts/ leaving a binary blob of keys\n");
    printf("  in          Attaches a .crypts/\n");
    printf("  bomb        Wipes and destroys the whole repo\n");
    printf("  vault       Turns the repo into one .crpspk and sends it\n");
    printf("  devault     Unpacks a .crpspk\n");
    printf("  switch      Switches a key for another one\n");
    printf("  script      Automates Crypts commands and workflows (cryptscript)\n\n");
    printf("Flags:\n");
    printf("  -d          Decrypt\n");
    printf("  -ip4 <addr> IPv4 address binding\n");
    printf("  -ip6 <addr> IPv6 address binding\n");
    printf("  -h, --help  Show this help message\n");
}