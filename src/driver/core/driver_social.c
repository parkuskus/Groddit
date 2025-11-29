#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "header/adt/adt-graph/adt-graph.h"
#include "header/core/social.h"

int main() {
    char *userPath = "src/driver/core/user.csv";
    char *socialPath = "src/driver/core/social.csv";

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
    printf("  follow <userA> <userB>\n");
    printf("  unfollow <userA> <userB>\n");
    printf("  followers <user>\n");
    printf("  following <user>\n");
    printf("  exit\n\n");

    while (1) {
        printf(">> ");
        scanf("%s", cmd);
        // Kalo udah login, simppan curUser
        // jadi, cuman scanf target User doang
        if (strcmp(cmd, "follow") == 0) {
            scanf("%s %s", curUser, targetUser);
            PerintahFollow(&G, map, curUser, targetUser);
        }

        else if (strcmp(cmd, "unfollow") == 0) {
            scanf("%s %s", curUser, targetUser);
            PerintahUnfollow(&G, map, curUser, targetUser);
        }

        else if (strcmp(cmd, "followers") == 0) {
            scanf("%s", curUser);
            PerintahFollowers(G, map, curUser);
        }

        else if (strcmp(cmd, "following") == 0) {
            scanf("%s", curUser);
            PerintahFollowing(G, map, curUser);
        }

        else if (strcmp(cmd, "exit") == 0) {
            printf("Keluar...\n");
            break;
        }

        else {
            printf("Perintah tidak dikenal\n");
        }

        printf("\n");
    }

    return 0;
}
    