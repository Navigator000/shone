#include "shone.h"
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"
#define LONESHA256_IMPLEMENTATION
#include "lonesha256.h"
#pragma GCC diagnostic pop

int builtin_plschecksum(char **args) {
    int i = 1;
    unsigned char hash[32];
    char combined[MAX_LINE] = {0};

    for (; args[i] != NULL; i++) {
        if (i > 1) {
            strncat(combined, " ", sizeof(combined) - strlen(combined) - 1); // string concat
        }
        strncat(combined, args[i], sizeof(combined) - strlen(combined) - 1);
    }

    if (i == 1) {
        printf(RED "shone: no args entered for plschecksum\n" RESET);
        return 1;
    }

    size_t len = strlen(combined);

    if (lonesha256(hash, (const unsigned char *)combined, len) != 0) {
        printf(RED "shone: sha256 failed\n" RESET);
        return 1;
    }

    char hex[65];
    for (int j = 0; j < 32; j++) {
        sprintf(hex + (j * 2), "%02x", hash[j]);  // print for mortals because we are not truly high    
    }  // enough to understand such a complex language
    hex[64] = '\0'; // the ending needs to be a null terminator otherwise it just becomes garbage

    printf("%s\n", hex); // yay for the human
    return 0;
}
