#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt/adt-sederhana/adt-sederhana.h"
#include "adt/adt-list-linier/list-linier.h"

boolean isUserExistInList(UserList l, char *usernameSearch)
{
    List p = l.userList;
    while (p != NULL)
    {
        if (strcmp(p->info.Element.user.username, usernameSearch) == 0)
        {
            return true;
        }
        p = p->next;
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
        p = p->next;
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
        p = p->next;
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
        p = p->next;
    }
    return jumlahPost;
}

voidprofil(char *userRequest, boolean login, UserList l, CommentList c, PostList p)
{
    User pengguna;
    int totalPost = 0;
    int totalComment = 0;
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
            totalPost = hitungPost(p, pengguna);
            totalComment = hitungComment(c, pengguna);

            displayUser(pengguna);
            printf("Posts: %d\n", totalPost);
            printf("Comments: %d\n", totalComment);
        }
    }
}