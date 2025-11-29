#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt/adt-sederhana/adt-sederhana.h"
#include "adt/adt-list-linier/list-linier.h"
#include "adt/adt-graph/adt-graph.h"
#include "adt/adt-sederhana/datetime.h"
#include "core/profil.h"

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
        if (strcmp(p->info.Element.user.username, usernameSearch) == 0)
        {
            *user = p->info.Element.user;
            return;
        }
        p = NEXT(p);
    }
}

char* getUsernameById(UserList l, char *userId)
{
    List p = l.userList;
    while (p != NULL)
    {
        if (strcmp(p->info.Element.user.userId, userId) == 0)
        {
            return p->info.Element.user.username;
        }
        p = NEXT(p);
    }
    return "Unknown";
}

int hitungComment(CommentList l, User userSearch)
{
    List p = l.commentList;
    int jumlahComment = 0;
    while (p != NULL)
    {
        if (p->info.data_type == ENUM_TYPE_COMMENT)
        {
            if (strcmp(p->info.Element.comment.authorId, userSearch.username) == 0)
            {
                jumlahComment++;
            }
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
        if (p->info.data_type == ENUM_TYPE_POST)
        {
            if (strcmp(p->info.Element.post.authorId, userSearch.username) == 0)
            {
                jumlahPost++;
            }
        }
        p = NEXT(p);
    }
    return jumlahPost;
}

void getLast3PostByUser(PostList l, char *username, Post *a, Post *b, Post *c)
{
    if (l.postList == NULL)
        return;

    int total = 0;
    List p = l.postList;
    // Count posts by user
    while (p != NULL)
    {
        if (p->info.data_type == ENUM_TYPE_POST)
        {
            if (strcmp(p->info.Element.post.authorId, username) == 0)
            {
                total++;
            }
        }
        p = NEXT(p);
    }

    if (total < 3)
        return;

    // Collect posts by user into an array to pick last 3
    Post *arr = (Post *)malloc(total * sizeof(Post));
    int idx = 0;
    p = l.postList;
    while (p != NULL)
    {
        if (p->info.data_type == ENUM_TYPE_POST)
        {
            if (strcmp(p->info.Element.post.authorId, username) == 0)
            {
                arr[idx++] = p->info.Element.post;
            }
        }
        p = NEXT(p);
    }

    // pick last three in order: a = oldest of three, c = newest
    *a = arr[total - 3];
    *b = arr[total - 2];
    *c = arr[total - 1];

    free(arr);
}

void findSubgroddit(SubgrodditList l, char *subgrodditId, Subgroddit *result)
{
    List p = l.subgrodditList;
    while (p != NULL)
    {
        if (strcmp(p->info.Element.subgroddit.subgrodditId, subgrodditId) == 0)
        {
            *result = p->info.Element.subgroddit;
            return;
        }
        p = NEXT(p);
    }
}

void profil(char *userRequest, boolean login, User accessUser, UserList l, CommentList c, PostList p, Graph G, UserMapping map, SubgrodditList sl)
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
            Subgroddit sub1;
            Post post2;
            Subgroddit sub2;
            Post post3;
            Subgroddit sub3;
            getLast3PostByUser(p, pengguna.username, &post1, &post2, &post3);
            findSubgroddit(sl, post1.subgrodditId, &sub1);
            findSubgroddit(sl, post2.subgrodditId, &sub2);
            findSubgroddit(sl, post3.subgrodditId, &sub3);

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
                printf("1. [%s] %s (%d)\n", sub3.name, post3.title, post3.upvotes);
                printf("posted ");
                displayDateTime(post3.createdAt);

                printf("2. [%s] %s (%d)\n", sub2.name, post2.title, post2.upvotes);
                printf("posted ");
                displayDateTime(post2.createdAt);

                printf("3. [%s] %s (%d)\n", sub1.name, post1.title, post1.upvotes);
                printf("posted ");
                displayDateTime(post1.createdAt);
            }
        }
        else
        {
            printf("Tidak ada pengguna dengan username %s. Harap periksa masukan anda!\n", userRequest);
        }
    }
}