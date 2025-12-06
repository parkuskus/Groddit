#include "header/core/social.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "header/utils/mesin/mesinkata.h"
#include "header/utils/wordutils.h"
#include "header/utils/stringutils.h"
#include "header/core/database.h"
void PerintahFollow(Graph *G, UserMapping map, const char *current_user, const char *target_user)
{
    int idx1 = findUserIndex(map, current_user);
    int idx2 = findUserIndex(map, target_user);
    if (idx1 == -1 || idx2 == -1)
    {
        printf("User tidak ditemukan\n");
        return;
    }
    char v1 = map.listUserChar[idx1];
    char v2 = map.listUserChar[idx2];
    int i = findVertexIndex(*G, v1);
    int j = findVertexIndex(*G, v2);
    if (i == -1 || j == -1)
    {
        printf("User tidak ditemukan\n");
        return;
    }
    if (i == j)
    {
        printf("Tidak bisa mengikuti diri sendiri\n");
        return;
    }
    if (G->matriksTetangga[i][j] == 1)
    {
        printf("Anda sudah mengikuti %s\n", target_user);
    }
    else
    {
        G->matriksTetangga[i][j] = 1;
        printf("Anda berhasil mengikuti %s\n", target_user);
    }
}

void PerintahUnfollow(Graph *G, UserMapping map, const char *current_user, const char *target_user)
{
    int idx1 = findUserIndex(map, current_user);
    int idx2 = findUserIndex(map, target_user);
    if (idx1 == -1 || idx2 == -1)
    {
        return;
    }
    char v1 = map.listUserChar[idx1];
    char v2 = map.listUserChar[idx2];
    int i = findVertexIndex(*G, v1);
    int j = findVertexIndex(*G, v2);
    if (i == -1 || j == -1)
    {
        printf("User tidak ditemukan\n");
        return;
    }
    if (i == j)
    {
        printf("Tidak bisa berhenti mengikuti diri sendiri\n");
        return;
    }
    if (G->matriksTetangga[i][j] == 1)
    {
        G->matriksTetangga[i][j] = 0;
        printf("Anda berhasil berhenti mengikuti %s\n", target_user);
    }
    else
    {
        printf("Anda sudah tidak mengikuti %s\n", target_user);
    }
}
void PerintahFollowers(Graph G, UserMapping map, const char *current_user)
{
    int cur_idx = findUserIndex(map, current_user);
    if (cur_idx == -1)
    {
        return;
    }
    char v1 = map.listUserChar[cur_idx];
    int i = findVertexIndex(G, v1);
    int count = 1;
    printf("Pengikut %s : \n", current_user);
    for (int k = 0; k < G.numVertex; k++)
    {
        if (k == i)
            continue;
        if (G.matriksTetangga[k][i] == 1)
        {
            ;
            printf("%d.   %s\n", count, map.listUserString[k]);
            count++;
        }
    }
    if (count == 1)
        printf("Tidak ada\n");
}

void PerintahFollowing(Graph G, UserMapping map, const char *current_user)
{
    int cur_idx = findUserIndex(map, current_user);
    if (cur_idx == -1)
    {
        return;
    }
    char v1 = map.listUserChar[cur_idx];
    int i = findVertexIndex(G, v1);
    int count = 1;
    printf("%s mengikuti:\n", current_user);
    for (int k = 0; k < G.numVertex; k++)
    {
        if (k == i)
            continue;
        if (G.matriksTetangga[i][k] == 1)
        {
            printf("%d.   %s\n", count, map.listUserString[k]);
            count++;
        }
    }
    if (count == 1)
        printf("Tidak ada\n");
}
void PerintahRekomendasi(Graph G, UserMapping map, const char *current_user){
    int cur_idx = findUserIndex(map, current_user);
    if(cur_idx == -1) {
        printf("User %s tidak ditemukan\n", current_user);
        return;
    }
    
    char v1 = map.listUserChar[cur_idx];
    int cur_graph_idx = findVertexIndex(G, v1);
    
    if(cur_graph_idx == -1) {
        printf("Graph index tidak ditemukan\n");
        return;
    }
    
    int numLevels;
    int *levelSize;
    int count = 1;
    char **hasilBFS = bfsAlgorithm(G, v1, &numLevels, &levelSize);
    if(hasilBFS == NULL || levelSize == NULL || numLevels <= 1) {
        if(hasilBFS) {
            for(int i = 0; i < numLevels; i++) {
                free(hasilBFS[i]);
            }
            free(hasilBFS);
        }
        if(levelSize) free(levelSize);
        return;
    }
    
    for(int i = 1; i < numLevels; i++){
        int levels = 1;
        int countmutual = 0 ;
        if(levelSize[i] <= 0) {
            continue;
        }
        for(int j = 0; j < levelSize[i]; j++){
            char recom_char = hasilBFS[i][j];
            int k = recom_char - '0';
            
            if(k < 0 || k >= G.numVertex) {
                continue;
            }
            
            if (G.matriksTetangga[cur_graph_idx][k] == 0) {
                printf("%d. %s", count, map.listUserString[k]);
                int count_mutual = 0;
                for(int p = 0 ; p < G.numVertex ; p++){
                    if(G.matriksTetangga[cur_graph_idx][p] && G.matriksTetangga[p][k]){
                        count_mutual++;
                    }
                }
                printf("( %d mutual connections)\n", count_mutual);
                count++;
            }
        }
        if(levels>3) break;
    }
    
    if (count == 1) {
        printf("Tidak ada rekomendasi\n");
    }
    
    if(hasilBFS) {
        for(int i = 0; i < numLevels; i++) {
            free(hasilBFS[i]);
        }
        free(hasilBFS);
    }
    if(levelSize) free(levelSize);
}

void handleSocial()
{
    // Read subcommand
    STARTWORD(USER_INPUT, NULL, NULL);
    if (EndWord)
    {
        printf("Usage: SOCIAL <FOLLOW|UNFOLLOW|FOLLOWERS|FOLLOWING> [args]\n");
        return;
    }

    char token[128];
    wordToString(&currentWord, token, sizeof(token));
    toUpperStr(token);

    // Build UserMapping from DB_USERS (same approach as other handlers)
    UserMapping map;
    int count = 0;
    List it = DB_USERS.userList;
    while (it != NULL)
    {
        count++;
        it = NEXT(it);
    }
    map.count = count;
    if (count > 0)
    {
        map.listUserString = (char **)malloc(count * sizeof(char *));
        map.listUserChar = (char *)malloc(count * sizeof(char));
        int i = 0;
        it = DB_USERS.userList;
        while (it != NULL && i < count)
        {
            map.listUserString[i] = it->info.Element.user.username;
            map.listUserChar[i] = (char)('0' + i);
            i++;
            it = NEXT(it);
        }
    }
    else
    {
        map.listUserString = NULL;
        map.listUserChar = NULL;
    }

    if (strcmp(token, "FOLLOW") == 0)
    {
        // read first arg
        ADVWORD();
        if (EndWord)
        {
            printf("Missing arguments. Usage: SOCIAL FOLLOW <userA> <userB> or SOCIAL FOLLOW <target>\n");
            if (map.listUserString)
                free(map.listUserString);
            if (map.listUserChar)
                free(map.listUserChar);
            return;
        }
        char arg1[256];
        wordToString(&currentWord, arg1, sizeof(arg1));

        // try to read second arg
        ADVWORD();
        char curUser[256];
        char targetUser[256];
        if (EndWord)
        {
            // only one arg provided -> act as current logged user follows arg1
            if (!DB_SESSION.isLoggedIn)
            {
                printf("Anda harus login untuk mengikuti pengguna\n");
                if (map.listUserString)
                    free(map.listUserString);
                if (map.listUserChar)
                    free(map.listUserChar);
                return;
            }
            strcpy(curUser, DB_SESSION.LoggedUser.username);
            strcpy(targetUser, arg1);
        }
        else
        {
            wordToString(&currentWord, targetUser, sizeof(targetUser));
            strcpy(curUser, arg1);
        }
        PerintahFollow(&DB_SOCIAL.socialGraph, map, curUser, targetUser);
    }
    else if (strcmp(token, "UNFOLLOW") == 0)
    {
        ADVWORD();
        if (EndWord)
        {
            printf("Missing arguments\n");
            if (map.listUserString)
                free(map.listUserString);
            if (map.listUserChar)
                free(map.listUserChar);
            return;
        }
        char arg1[256];
        wordToString(&currentWord, arg1, sizeof(arg1));
        ADVWORD();
        char curUser[256];
        char targetUser[256];
        if (EndWord)
        {
            if (!DB_SESSION.isLoggedIn)
            {
                printf("Anda harus login untuk berhenti mengikuti pengguna\n");
                if (map.listUserString)
                    free(map.listUserString);
                if (map.listUserChar)
                    free(map.listUserChar);
                return;
            }
            strcpy(curUser, DB_SESSION.LoggedUser.username);
            strcpy(targetUser, arg1);
        }
        else
        {
            wordToString(&currentWord, targetUser, sizeof(targetUser));
            strcpy(curUser, arg1);
        }
        PerintahUnfollow(&DB_SOCIAL.socialGraph, map, curUser, targetUser);
    }
    else if (strcmp(token, "FOLLOWERS") == 0)
    {
        ADVWORD();
        if (EndWord)
        {
            printf("Missing user\n");
            if (map.listUserString)
                free(map.listUserString);
            if (map.listUserChar)
                free(map.listUserChar);
            return;
        }
        char user[256];
        wordToString(&currentWord, user, sizeof(user));
        PerintahFollowers(DB_SOCIAL.socialGraph, map, user);
    }
    else if (strcmp(token, "FOLLOWING") == 0)
    {
        ADVWORD();
        if (EndWord)
        {
            printf("Missing user\n");
            if (map.listUserString)
                free(map.listUserString);
            if (map.listUserChar)
                free(map.listUserChar);
            return;
        }
        char user[256];
        wordToString(&currentWord, user, sizeof(user));
        PerintahFollowing(DB_SOCIAL.socialGraph, map, user);
    }
    else
    {
        printf("perintah SOCIAL tidak dikenali\n");
    }

    if (map.listUserString)
        free(map.listUserString);
    if (map.listUserChar)
        free(map.listUserChar);
    return;
}

void buildUserMapping(UserMapping *map)
{
    int count = 0;
    List it = DB_USERS.userList;
    while (it != NULL)
    {
        count++;
        it = NEXT(it);
    }
    map->count = count;
    if (count > 0)
    {
        map->listUserString = (char **)malloc(count * sizeof(char *));
        map->listUserChar = (char *)malloc(count * sizeof(char));
        int i = 0;
        it = DB_USERS.userList;
        while (it != NULL && i < count)
        {
            map->listUserString[i] = it->info.Element.user.username;
            map->listUserChar[i] = (char)('0' + i);
            i++;
            it = NEXT(it);
        }
    }
    else
    {
        map->listUserString = NULL;
        map->listUserChar = NULL;
    }
}

void freeUserMapping(UserMapping *map)
{
    if (map->listUserString)
        free(map->listUserString);
    if (map->listUserChar)
        free(map->listUserChar);
}

void handleFollow()
{
    STARTWORD(USER_INPUT, NULL, NULL);
    if (EndWord)
    {
        printf("Missing arguments. Usage: FOLLOW <userA> <userB> or FOLLOW <target>\n");
        return;
    }
    char arg1[256];
    wordToString(&currentWord, arg1, sizeof(arg1));

    ADVWORD();
    char curUser[256];
    char targetUser[256];
    if (EndWord)
    {
        if (!DB_SESSION.isLoggedIn)
        {
            printf("Anda harus login untuk mengikuti pengguna\n");
            return;
        }
        strcpy(curUser, DB_SESSION.LoggedUser.username);
        strcpy(targetUser, arg1);
    }
    else
    {
        wordToString(&currentWord, targetUser, sizeof(targetUser));
        strcpy(curUser, arg1);
    }

    UserMapping map;
    buildUserMapping(&map);
    PerintahFollow(&DB_SOCIAL.socialGraph, map, curUser, targetUser);
    freeUserMapping(&map);
}

void handleUnfollow()
{
    STARTWORD(USER_INPUT, NULL, NULL);
    if (EndWord)
    {
        printf("Missing arguments. Usage: UNFOLLOW <userA> <userB> or UNFOLLOW <target>\n");
        return;
    }
    char arg1[256];
    wordToString(&currentWord, arg1, sizeof(arg1));
    ADVWORD();
    char curUser[256];
    char targetUser[256];
    if (EndWord)
    {
        if (!DB_SESSION.isLoggedIn)
        {
            printf("Anda harus login untuk berhenti mengikuti pengguna\n");
            return;
        }
        strcpy(curUser, DB_SESSION.LoggedUser.username);
        strcpy(targetUser, arg1);
    }
    else
    {
        wordToString(&currentWord, targetUser, sizeof(targetUser));
        strcpy(curUser, arg1);
    }

    UserMapping map;
    buildUserMapping(&map);
    PerintahUnfollow(&DB_SOCIAL.socialGraph, map, curUser, targetUser);
    freeUserMapping(&map);
}

void handleFollowers()
{
    STARTWORD(USER_INPUT, NULL, NULL);
    if (EndWord)
    {
        printf("Missing user. Usage: FOLLOWERS <user>\n");
        return;
    }
    char user[256];
    wordToString(&currentWord, user, sizeof(user));
    UserMapping map;
    buildUserMapping(&map);
    PerintahFollowers(DB_SOCIAL.socialGraph, map, user);
    freeUserMapping(&map);
}

void handleFollowing()
{
    STARTWORD(USER_INPUT, NULL, NULL);
    if (EndWord)
    {
        printf("Missing user. Usage: FOLLOWING <user>\n");
        return;
    }
    char user[256];
    wordToString(&currentWord, user, sizeof(user));
    UserMapping map;
    buildUserMapping(&map);
    PerintahFollowing(DB_SOCIAL.socialGraph, map, user);
    freeUserMapping(&map);
}

void handleReccomendation()
{
    //STARTWORD(USER_INPUT, NULL, NULL);
    if (EndWord)
    {
        printf("Missing user. Usage: FOLLOWING <user>\n");
        return;
    }
    char user[256];
    wordToString(&currentWord, user, sizeof(user));
    UserMapping map;
    buildUserMapping(&map);
    PerintahRekomendasi(DB_SOCIAL.socialGraph, map, DB_SESSION.LoggedUser.username);
    freeUserMapping(&map);
}