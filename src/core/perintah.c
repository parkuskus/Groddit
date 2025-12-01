#include <stdio.h>

#include "header/utils/mesin/mesinkata.h"
#include "header/utils/stringutils.h"
#include "header/core/database.h"
#include "header/core/pengguna.h"
#include "header/core/profil.h"

void main_loop()
{
    init_database();

    while (1)
    {
        printf(">> ");

        STARTWORD(USER_INPUT, NULL, NULL);
        if (EndWord)
        {
            continue;
        }

        char cmd[256];

        int i;
        for (i = 0; i < currentWord.Length && i < 255; i++)
        {
            cmd[i] = currentWord.TabWord[i];
        }
        cmd[i] = '\0';

        toUpperStr(cmd);

        if (myStrCmp(cmd, "REGISTER") == 0)
        {
            handleRegister();
        }
        else if (myStrCmp(cmd, "LOGIN") == 0)
        {
            handleLogin();
        }
        else if (myStrCmp(cmd, "LOGOUT") == 0)
        {
            handleLogout();
        }
        else if (myStrCmp(cmd, "QUIT") == 0)
        {
            handleQuit();
        }
        else if (myStrCmp(cmd, "PROFIL") == 0)
        {
            handleProfil();
        }
        else
        {
            printf("Perintah '%s' tidak dikenali!\n", cmd);
        }
    }
}
