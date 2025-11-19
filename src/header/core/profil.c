#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt/adt-sederhana/adt-sederhana.h"
#include "adt/adt-list-linier/list-linier.h"
#include "adt/adt-graph/adt-graph.h"
#include "adt/adt-sederhana/datetime.h"

boolean isUserExistInList(UserList l, char *usernameSearch)
{
    List p = l.userList;
    while (p != NULL)
    {
        if (strcmp(p->info.Element.user.username, usernameSearch) == 0)
        {
            return true;
        }
        p = NEXT(p);
    }
    return false;
}

void copyProfil(UserList l, char *usernameSearch, User *user)
{
    List p = l.userList;
    while (p != NULL)
    {
        if (isUserExistInList(l, usernameSearch))
        {
            *user = p->info.Element.user;
            break;
        }
        p = NEXT(p);
    }
}

int hitungComment(CommentList l, User userSearch)
{
    List p = l.commentList;
    int jumlahComment = 0;
    while (p != NULL)
    {
        if (strcmp(p->info.Element.user.username, userSearch.username) == 0)
        {
            jumlahComment++;
        }
        p = NEXT(p);
    }
    return jumlahComment;
}

int hitungPost(PostList l, User userSearch)
{
    List p = l.postList;
    int jumlahPost = 0;
    while (p != NULL)
    {
        if (strcmp(p->info.Element.user.username, userSearch.username) == 0)
        {
            jumlahPost++;
        }
        p = NEXT(p);
    }
    return jumlahPost;
}

void getLast3Post(PostList l, Post *a, Post *b, Post *c)
{
    if (l.postList == NULL)
        return;

    int panjangList = length(l.postList);
    List p = l.postList;

    // Cek apakah panjang list minimal 3
    if (panjangList < 3)
    {
        return;
    }
    else
    {
        // Traversal sampai ke elemen ke-(n-3)
        for (int i = 0; i < panjangList - 3; i++)
        {
            p = NEXT(p);
        }
        // Ambil 3 Elemen terakhir
        *a = INFO(p).Element.post;
        *b = INFO(NEXT(p)).Element.post;
        *c = INFO(NEXT(NEXT(p))).Element.post;
    }
}

void profil(char *userRequest, boolean login, User accessUser, UserList l, CommentList c, PostList p, Graph G, UserMapping map)
{
    User pengguna;
    // Kasus pengguna tidak login
    if (!login)
    {
        printf("Maaf, anda belum login ke dalam sistem!\n");
        printf("Silahkan login terlebih dahulu dengan akun anda\n");
    }
    // Kasus pengguna login
    else
    {
        if (isUserExistInList(l, userRequest))
        {
            copyProfil(l, userRequest, &pengguna);
            int totalPost = hitungPost(p, pengguna);
            int totalComment = hitungComment(c, pengguna);
            int totalFollowers = countFollower(G, map, userRequest);
            int totalFollowing = countFollowing(G, map, userRequest);
            Post post1;
            Post post2;
            Post post3;
            getLast3Post(p, &post1, &post2, &post3);

            displayUser(pengguna);
            printf("Posts: %d\n", totalPost);
            printf("Comments: %d\n", totalComment);
            printf("Followers: %d\n", totalFollowers);
            printf("Following: %d\n", totalFollowing);

            printf("\n");

            if (isFollowing(G, map, accessUser.username, pengguna.username))
            {
                printf("Anda mengikuti pengguna ini!\n");
            }
            else
            {
                printf("Anda tidak mengikuti pengguna ini!\n");
            }

            printf("\n");

            if (totalPost < 3)
            {
                printf("Maaf, anda memiliki kurang dari 3 post!\n");
            }
            else
            {
                printf("1. [%s] %s (%d)\n", post3.subgrodditId, post3.title, post3.upvotes);
                printf("posted ");
                displayDateTime(post3.createdAt);

                printf("2. [%s] %s (%d)\n", post2.subgrodditId, post2.title, post2.upvotes);
                printf("posted ");
                displayDateTime(post2.createdAt);

                printf("3. [%s] %s (%d)\n", post3.subgrodditId, post3.title, post3.upvotes);
                printf("posted ");
                displayDateTime(post3.createdAt);
            }
        }
        else
        {
            printf("Tidak ada pengguna dengan username %s. Harap periksa masukan anda!\n", userRequest);
        }
    }
}