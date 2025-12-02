#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "header/adt/adt-graph/adt-graph.h"
#include "header/core/social.h"
#include "header/utils/mesin/mesinkata.h"
#include "header/utils/mesin/mesinkarakter.h"
#include "header/utils/wordutils.h"

// gcc -I src -I src/header -o driver_social \
  src/driver/core/driver_social.c \
  src/core/social.c \
  src/adt/adt-graph/adt-graph.c \
  src/utils/mesin/mesinkata.c \
  src/utils/mesin/mesinkarakter.c \
  src/utils/wordutils.c

//./driver_social

int main()
{
    char *userPath = "src/driver/core/test_user.csv";
    char *socialPath = "src/driver/core/test_social.csv";

    // Load dari file
    UserMapping map = loadUsers(userPath);
    Graph G = initGraphFromUserList(map);
    loadEdgesFromCSV(&G, map, socialPath);

    printf("=== DATA AWAL ===\n");
    printGraph(G);
    printMatrix(G);

    char cmd[50];
    char curUser[50];
    char targetUser[50];

    printf("\n=== DRIVER SOCIAL TESTING ===\n");
    printf("Perintah yang tersedia:\n");
    printf("  FOLLOW <userA> <userB>\n");
    printf("  UNFOLLOW <userA> <userB>\n");
    printf("  FOLLOWERS <user>\n");
    printf("  FOLLOWING <user>\n");
    printf("  EXIT\n\n");

    while (1)
    {
        printf(">> ");
        STARTWORD(USER_INPUT, NULL, NULL);
        if (EndWord)
        {
            continue;
        }

        char token[64];
        wordToString(&currentWord, token, sizeof(token));

        if (strcmp(token, "FOLLOW") == 0)
        {
            // read two args: curUser targetUser
            ADVWORD();
            if (EndWord)
            {
                printf("Missing arguments. Usage: follow <userA> <userB>\n\n");
                continue;
            }
            wordToString(&currentWord, curUser, sizeof(curUser));
            ADVWORD();
            if (EndWord)
            {
                printf("Missing target user. Usage: follow <userA> <userB>\n\n");
                continue;
            }
            wordToString(&currentWord, targetUser, sizeof(targetUser));
            PerintahFollow(&G, map, curUser, targetUser);
        }

        else if (strcmp(token, "UNFOLLOW") == 0)
        {
            ADVWORD();
            if (EndWord)
            {
                printf("Missing arguments. Usage: unfollow <userA> <userB>\n\n");
                continue;
            }
            wordToString(&currentWord, curUser, sizeof(curUser));
            ADVWORD();
            if (EndWord)
            {
                printf("Missing target user. Usage: unfollow <userA> <userB>\n\n");
                continue;
            }
            wordToString(&currentWord, targetUser, sizeof(targetUser));
            PerintahUnfollow(&G, map, curUser, targetUser);
        }

        else if (strcmp(token, "FOLLOWERS") == 0)
        {
            ADVWORD();
            if (EndWord)
            {
                printf("Missing user. Usage: followers <user>\n\n");
                continue;
            }
            wordToString(&currentWord, curUser, sizeof(curUser));
            PerintahFollowers(G, map, curUser);
        }

        else if (strcmp(token, "FOLLOWING") == 0)
        {
            ADVWORD();
            if (EndWord)
            {
                printf("Missing user. Usage: following <user>\n\n");
                continue;
            }
            wordToString(&currentWord, curUser, sizeof(curUser));
            PerintahFollowing(G, map, curUser);
        }

        else if (strcmp(token, "EXIT") == 0)
        {
            printf("Keluar...\n");
            break;
        }

        else
        {
            printf("Perintah tidak dikenal\n");
        }

        printf("\n");
    }

    return 0;
}
