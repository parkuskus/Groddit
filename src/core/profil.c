#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt/adt-sederhana/adt-sederhana.h"
#include "adt/adt-list-linier/list-linier.h"
#include "adt/adt-graph/adt-graph.h"
#include "adt/adt-sederhana/datetime.h"
#include "core/profil.h"
#include "header/core/database.h"
#include "header/utils/mesin/mesinkata.h"
#include "header/utils/wordutils.h"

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

// Count comments in a comment tree authored by `username`
static int countInTree(Tree *T, const char *username)
{
    if (T == NULL)
        return 0;
    int cnt = 0;
    if (T->data.commentId != 0 && T->data.authorId != NULL && strcmp(T->data.authorId, username) == 0)
    {
        cnt++;
    }
    for (int i = 0; i < T->numChildren; ++i)
    {
        cnt += countInTree(T->children[i], username);
    }
    return cnt;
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

int hitungComment(CommentList l, User userSearch)
{
    /* New paradigm: commentList is a list of Tree* (ENUM_TYPE_TREE_PTR).
       Count comments authored by user by traversing each tree in the list.
       For backward compatibility, if a node is ENUM_TYPE_COMMENT, count it directly. */
    int jumlahComment = 0;
    List p = l.commentList;

    // use file-scope helper `countInTree` to count comments inside each Tree*

    while (p != NULL)
    {
        if (p->info.data_type == ENUM_TYPE_TREE_PTR)
        {
            Tree *tree = INFO(p).Element.treePtr;
            jumlahComment += countInTree(tree, userSearch.username);
        }
        else if (p->info.data_type == ENUM_TYPE_COMMENT)
        {
            if (strcmp(p->info.Element.comment.authorId, userSearch.userId) == 0)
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
    int post_count = 0;
    while (p != NULL)
    {
        post_count++;
        if (p->info.data_type == ENUM_TYPE_POST)
        {
            if (strcmp(p->info.Element.post.authorId, userSearch.userId) == 0)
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
            displayUserWithoutPassword(pengguna);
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
                Post post1, post2, post3;
                Subgroddit sub1, sub2, sub3;
                getLast3PostByUser(p, pengguna.username, &post1, &post2, &post3);
                if (post3.subgrodditId != NULL)
                    findSubgroddit(sl, post3.subgrodditId, &sub3);
                else
                    memset(&sub3, 0, sizeof(sub3));
                if (post2.subgrodditId != NULL)
                    findSubgroddit(sl, post2.subgrodditId, &sub2);
                else
                    memset(&sub2, 0, sizeof(sub2));
                if (post1.subgrodditId != NULL)
                    findSubgroddit(sl, post1.subgrodditId, &sub1);
                else
                    memset(&sub1, 0, sizeof(sub1));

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

void traverseAndAppendComments(Tree *T, CommentList *out)
{
    if (T == NULL)
        return;
    if (T->data.commentId != 0)
    {
        ElType e;
        e.data_type = ENUM_TYPE_COMMENT;
        Comment cd = T->data;
        e.Element.comment = makeComment(cd.commentId, cd.postId, cd.authorId, cd.parentCommentId, cd.content, cd.upvotes, cd.downvotes);
        insertLast(&out->commentList, e);
    }
    for (int i = 0; i < T->numChildren; ++i)
        traverseAndAppendComments(T->children[i], out);
}

void handleProfil()
{
    // Read username argument from input
    // STARTWORD(USER_INPUT, NULL, NULL);
    ADVWORD();
    if (EndWord)
    {
        return;
    }
    char username[256];
    wordToString(&currentWord, username, sizeof(username));
    // Build UserMapping from DB_USERS
    UserMapping map;
    int count = 0;
    List it = DB_USERS.userList;
    while (it != NULL)
    {
        count++;
        it = NEXT(it);
    }
    fflush(stdout);
    map.count = count;
    if (count > 0)
    {
        map.listUserString = (char**)malloc(count * sizeof(char *));
        
        map.listUserChar = (char*)malloc(count * sizeof(char));
        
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
    fflush(stdout);
    // Build temporary PostList and SubgrodditList wrappers from DB_* wrappers
    PostList tmpPostList;
    tmpPostList.postList = DB_POSTS.postList;

    SubgrodditList tmpSubList;
    tmpSubList.subgrodditList = DB_SUBGRODDIT.subgrodditList;
    // Build temporary CommentList by traversing the comment tree and copying comments
    
    CommentList tmpCommentList;
    tmpCommentList.commentList = NULL;

    // Traverse list of Trees in DB_COMMENTS.commentTree
    if (!isEmpty(DB_COMMENTS.commentTreeList))
    {
        List p = DB_COMMENTS.commentTreeList;
        while (p != NULL)
        {
            if (p->info.data_type == ENUM_TYPE_TREE_PTR)
            {
                Tree *tree = p->info.Element.treePtr;
                traverseAndAppendComments(tree, &tmpCommentList);
            }
            p = NEXT(p);
        }
    }
    else
    {
    }
    // printf("DEBUG: tmpCommentList created\n"); fflush(stdout);
    // tmpCommentList.commentList = NULL;
    // if (DB_COMMENTS.commentTree != NULL)
    // {
    //     traverseAndAppendComments(DB_COMMENTS.commentTree, &tmpCommentList);
    // }
    // else{
    // }
    //tmpCommentList.commentList = NULL;

    // Call profil using database globals (wrapping underlying lists)
    profil(username,
           DB_SESSION.isLoggedIn,
           DB_SESSION.LoggedUser,
           DB_USERS,
           tmpCommentList,
           tmpPostList,
           DB_SOCIAL.socialGraph,
           map,
           tmpSubList);

    // tmpCommentList points to DB_COMMENTS.commentTree; do not free its nodes here

    // free mapping arrays (strings are owned elsewhere)
    if (map.listUserString)
        free(map.listUserString);
    if (map.listUserChar)
        free(map.listUserChar);
}

char *getUsernameById(UserList l, char *userId)
{
    List p = l.userList;
    while (p != NULL)
    {
        if (p->info.data_type == ENUM_TYPE_USER)
        {
            if (strcmp(p->info.Element.user.userId, userId) == 0)
            {
                return p->info.Element.user.username;
            }
        }
        p = NEXT(p);
    }
    return "Unknown";
}

Address findUserById(char *userId)
{
    List p = DB_USERS.userList;
    while (p != NULL)
    {
        if (p->info.data_type == ENUM_TYPE_USER)
        {
            if (strcmp(p->info.Element.user.userId, userId) == 0)
            {
                return p;
            }
        }
        p = NEXT(p);
    }
    return NULL;
}
