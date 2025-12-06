#include <stdio.h>
#include <stdlib.h>

#include "header/core/database.h"
#include "header/core/voting.h"
#include "header/adt/adt-sederhana/user.h"
#include "header/adt/adt-sederhana/post.h"
#include "header/adt/adt-sederhana/comment.h"
#include "header/adt/adt-sederhana/datetime.h"
#include "header/adt/adt-list-linier/list-linier.h"
#include "header/adt/adt-tree/adt-tree.h"
#include "header/utils/mesin/mesinkata.h"
#include "header/utils/stringutils.h"

void simulateInput(const char *text)
{
    STARTWORD(STRING_INPUT, (char *)text, NULL);
}

void addDummyUser(char *id, char *username)
{
    User u = makeuser(id, username, "password123", 0, getTimeNow());
    ElType e;
    e.data_type = ENUM_TYPE_USER;
    e.Element.user = u;
    insertLast(&DB_USERS.userList, e);
}

void addDummyPost(char *postId, char *authorId)
{
    Post p = makePost(
        postId,
        "SUBG001",
        authorId,
        "Judul Dummy",
        "Isi post dummy",
        getTimeNow(),
        0,
        0);
    ElType e;
    e.data_type = ENUM_TYPE_POST;
    e.Element.post = p;
    insertLast(&DB_POSTS.postList, e);
}

void addDummyComment(int commentId, char *authorId, char *parentPostId)
{
    Comment c = makeComment(
        commentId,
        parentPostId,
        authorId,
        -1,
        "isi komentar dummy",
        0,
        0);

    Tree *newRoot = createTreeFromComment(c);

    ElType e;
    e.data_type = ENUM_TYPE_TREE_PTR;
    e.Element.treePtr = newRoot;
    insertLast(&DB_COMMENTS.commentTreeList, e);
}

int main()
{
    printf("DRIVER VOTING\n");

    init_database();

    addDummyUser("USER001", "kalyca");
    addDummyUser("USER002", "aufar");

    DB_SESSION.isLoggedIn = 1;
    DB_SESSION.LoggedUser = makeuser("USER001", "kalyca", "password123", 0, getTimeNow());

    addDummyPost("POST001", "USER002");
    addDummyComment(1, "USER002", "POST001");

    printf("\nDummy data siap!\n");
    printf("USER001 akan melakukan voting pada POST001 dan komentar 1.\n\n");

    printf("Test Upvote POST001\n");
    simulateInput("POST001");
    handleUpvote();

    Address firstPostAddr = DB_POSTS.postList;
    if (firstPostAddr != NULL)
    {
        printf("Post upvotes: %d\n", INFO(firstPostAddr).Element.post.upvotes);
    }
    else
    {
        printf("Post tidak ditemukan di DB_POSTS.\n");
    }

    Address uaddr = DB_USERS.userList;
    if (uaddr != NULL)
    {
        Address next = NEXT(uaddr);
        if (next != NULL)
        {
            printf("USER002 karma: %d\n\n", INFO(next).Element.user.karma);
        }
        else
        {
            printf("USER002 tidak ditemukan di DB_USERS.\n\n");
        }
    }
    else
    {
        printf("DB_USERS kosong.\n\n");
    }

    printf("Test Downvote Comment 1\n");
    simulateInput("1");
    handleDownvote();

    if (!isEmpty(DB_COMMENTS.commentTreeList))
    {
        List p = DB_COMMENTS.commentTreeList;
        Tree *root = NULL;
        if (p != NULL && p->info.data_type == ENUM_TYPE_TREE_PTR)
        {
            root = p->info.Element.treePtr;
        }

        Tree *firstCommentNode = NULL;
        if (root != NULL && root->numChildren > 0)
        {
            firstCommentNode = root->children[0];
        }

        if (firstCommentNode != NULL)
        {
            printf("Comment downvotes: %d\n", firstCommentNode->data.downvotes);
        }
        else
        {
            printf("Comment node tidak ditemukan di tree.\n");
        }
    }
    else
    {
        printf("DB_COMMENTS.commentTreeList kosong.\n");
    }

    uaddr = DB_USERS.userList;
    if (uaddr != NULL)
    {
        Address next = NEXT(uaddr);
        if (next != NULL)
        {
            printf("USER002 karma: %d\n\n", INFO(next).Element.user.karma);
        }
        else
        {
            printf("USER002 tidak ditemukan di DB_USERS.\n\n");
        }
    }

    printf("Test Unvote POST001\n");
    simulateInput("POST001");
    handleUnvote();

    if (firstPostAddr != NULL)
    {
        printf("Post upvotes (after unvote): %d\n", INFO(firstPostAddr).Element.post.upvotes);
    }

    uaddr = DB_USERS.userList;
    if (uaddr != NULL)
    {
        Address next = NEXT(uaddr);
        if (next != NULL)
        {
            printf("USER002 karma: %d\n\n", INFO(next).Element.user.karma);
        }
    }

    printf("DRIVER SELESAI\n");
    return 0;
}
