#include "header/core/social.h"
#include <stdio.h>
void PerintahFollow(Graph *G, UserMapping map, const char *current_user, const char *target_user){
    int idx1 = findUserIndex(map, current_user);
    int idx2 = findUserIndex(map, target_user);
    if (idx1 == -1 || idx2 == -1)
    {
        printf("User tidak ditemukan");
        return;
    }
    char v1 = map.listUserChar[idx1];
    char v2 = map.listUserChar[idx2];
    int i = findVertexIndex(*G, v1);
    int j = findVertexIndex(*G, v2);
    if(i==j){
        printf("Tidak bisa mengikuti diri sendiri\n");
        return;
    }
    if (i == -1 || j == -1)
    {
        printf("User tidak ditemukan\n");
        return;
    }
    if(G->matriksTetangga[i][j]==1){
        printf("Anda sudah mengikuti %s\n",target_user);
    }
    else{
        G->matriksTetangga[i][j]=1;
        printf("Anda berhasil mengikuti %s\n",target_user);
    }
}


void PerintahUnfollow(Graph *G, UserMapping map, const char *current_user, const char *target_user){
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
    if(i==j){
        printf("Tidak bisa berhenti mengikuti diri sendiri\n");
    }
    if (i == -1 || j == -1)
    {
        printf("User tidak ditemukan\n");
        return;
    }
    if(G->matriksTetangga[i][j]==1){
        G->matriksTetangga[i][j] = 0;
        printf("Anda berhasil berhenti mengikuti %s\n",target_user);
    }
    else{
        printf("Anda sudah tidak mengikuti %s\n",target_user);
    }
}
void PerintahFollowers(Graph G, UserMapping map, const char *current_user){
    int cur_idx = findUserIndex(map,current_user);
    if(cur_idx == -1){
        return;
    }
    char v1 = map.listUserChar[cur_idx];
    int i = findVertexIndex(G,v1);
    int count = 1 ;
    printf("Pengikut %s : \n",current_user);
    for(int k = 0 ; k < G.numVertex ; k++){
        if(k==i) continue;
        if(G.matriksTetangga[k][i]==1){;
            printf("%d.   %s\n",count, map.listUserString[k] );
            count++;
        }
    }
    if(count==1) printf("Tidak ada\n");
}

void PerintahFollowing(Graph G, UserMapping map, const char *current_user){
    int cur_idx = findUserIndex(map,current_user);
    if(cur_idx == -1){
        return;
    }
    char v1 = map.listUserChar[cur_idx];
    int i = findVertexIndex(G,v1);
    int count = 1 ;
    printf("%s mengikuti:\n",current_user);
    for(int k = 0 ; k < G.numVertex ; k++){
        if(k==i) continue;
        if(G.matriksTetangga[i][k]==1){
            printf("%d.   %s\n",count, map.listUserString[k]);
            count++;
        }
    }
    if(count == 1) printf("Tidak ada\n");
}

