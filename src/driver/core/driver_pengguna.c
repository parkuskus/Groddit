#include <stdio.h>

#include "utils/mesin/mesinkata.h"
#include "utils/stringutils.h"
#include "utils/wordutils.h"
#include "core/database.h"
#include "core/pengguna.h"

int main() {
    printf("DRIVER PENGGUNA\n");
    printf("Fitur:\n");
    printf("- REGISTER\n");
    printf("- LOGIN\n");
    printf("- LOGOUT\n");
    printf("- QUIT\n");
    printf("\n\n");

    init_database();

    while (1) {
        printf(">> ");

        STARTWORD(USER_INPUT, NULL, NULL);
        if (EndWord){
            continue;
        }

        char cmd[256];
        wordToString(&currentWord, cmd, sizeof(cmd));
        toUpperStr(cmd);

        if (myStrCmp(cmd, "REGISTER") == 0) {
            handleRegister();
        }
        else if (myStrCmp(cmd, "LOGIN") == 0) {
            handleLogin();
        }
        else if (myStrCmp(cmd, "LOGOUT") == 0) {
            handleLogout();
        }
        else if (myStrCmp(cmd, "QUIT") == 0) {
            handleQuit();
        }
        else {
            printf("[DRIVER] Unknown command: %s\n", cmd);
        }
    }

    return 0;
}
