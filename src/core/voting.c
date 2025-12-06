#include <stdio.h>
#include <stdlib.h>

#include "header/core/voting.h"
#include "header/core/database.h"
#include "header/core/profil.h"

#include "header/utils/mesin/mesinkata.h"
#include "header/utils/stringutils.h"
#include "header/utils/wordutils.h"

#include "header/adt/adt-sederhana/post.h"
#include "header/adt/adt-sederhana/comment.h"
#include "header/adt/adt-sederhana/vote.h"
#include "header/adt/adt-tree/adt-tree.h"

static Tree *findCommentNode_tree(Tree *root, int cid)
{
    if (root == NULL)
    {
        return NULL;
    }

    if (root->data.commentId == cid)
    {
        return root;
    }

    for (int i = 0; i < root->numChildren; i++)
    {
        Tree *p = findCommentNode_tree(root->children[i], cid);
        if (p != NULL)
        {
            return p;
        }
    }

    return NULL;
}

// search for a comment id across the list-of-tree DB_COMMENTS.commentTree
static Tree *findCommentNodeInList(List list, int cid)
{
    List p = list;
    while (p != NULL)
    {
        if (p->info.data_type == ENUM_TYPE_TREE_PTR && p->info.Element.treePtr != NULL)
        {
            Tree *res = findCommentNode_tree(p->info.Element.treePtr, cid);
            if (res != NULL)
                return res;
        }
        p = NEXT(p);
    }
    return NULL;
}

static Address findPostNode(const char *pid)
{
    Address p = DB_POSTS.postList;
    while (p != NULL)
    {
        if (myStrCmp(INFO(p).Element.post.postId, pid) == 0)
        {
            return p;
        }
        p = NEXT(p);
    }
    return NULL;
}

static void applyUpvote(const char *id, int isPost)
{
    if (isPost)
    {
        Address p = findPostNode(id);
        if (p == NULL)
        {
            return;
        }

        INFO(p).Element.post.upvotes++;

        Address u = findUserById(INFO(p).Element.post.authorId);
        if (u != NULL)
        {
            INFO(u).Element.user.karma++;
        }

        return;
    }

    int cid = atoi(id);
    Tree *node = findCommentNodeInList(DB_COMMENTS.commentTreeList, cid);
    if (node == NULL)
    {
        return;
    }

    node->data.upvotes++;

    Address a = findUserById(node->data.authorId);
    if (a != NULL)
    {
        INFO(a).Element.user.karma++;
    }
}

static void applyDownvote(const char *id, int isPost)
{
    if (isPost)
    {
        Address p = findPostNode(id);
        if (p == NULL)
        {
            return;
        }

        INFO(p).Element.post.downvotes++;

        Address u = findUserById(INFO(p).Element.post.authorId);
        if (u != NULL)
        {
            INFO(u).Element.user.karma--;
        }

        return;
    }

    int cid = atoi(id);
    Tree *node = findCommentNodeInList(DB_COMMENTS.commentTreeList, cid);
    if (node == NULL)
    {
        return;
    }

    node->data.downvotes++;

    Address a = findUserById(node->data.authorId);
    if (a != NULL)
    {
        INFO(a).Element.user.karma--;
    }
}

static void undoUpvote(const char *id, int isPost)
{
    if (isPost)
    {
        Address p = findPostNode(id);
        if (p == NULL)
        {
            return;
        }

        if (INFO(p).Element.post.upvotes > 0)
        {
            INFO(p).Element.post.upvotes--;
        }

        Address u = findUserById(INFO(p).Element.post.authorId);
        if (u != NULL)
        {
            INFO(u).Element.user.karma--;
        }

        return;
    }

    int cid = atoi(id);
    Tree *node = findCommentNodeInList(DB_COMMENTS.commentTreeList, cid);
    if (node == NULL)
    {
        return;
    }

    if (node->data.upvotes > 0)
    {
        node->data.upvotes--;
    }

    Address a = findUserById(node->data.authorId);
    if (a != NULL)
    {
        INFO(a).Element.user.karma--;
    }
}

static void undoDownvote(const char *id, int isPost)
{
    if (isPost)
    {
        Address p = findPostNode(id);
        if (p == NULL)
        {
            return;
        }

        if (INFO(p).Element.post.downvotes > 0)
        {
            INFO(p).Element.post.downvotes--;
        }

        Address u = findUserById(INFO(p).Element.post.authorId);
        if (u != NULL)
        {
            INFO(u).Element.user.karma++;
        }

        return;
    }

    int cid = atoi(id);
    Tree *node = findCommentNodeInList(DB_COMMENTS.commentTreeList, cid);
    if (node == NULL)
    {
        return;
    }

    if (node->data.downvotes > 0)
    {
        node->data.downvotes--;
    }

    Address a = findUserById(node->data.authorId);
    if (a != NULL)
    {
        INFO(a).Element.user.karma++;
    }
}

static int isPost(const char *id)
{
    return findPostNode(id) != NULL;
}

static int isComment(const char *id)
{
    int cid = atoi(id);
    if (cid <= 0)
    {
        return 0;
    }
    return findCommentNodeInList(DB_COMMENTS.commentTreeList, cid) != NULL;
}

static void execVote(const char *vtype)
{
    if (!DB_SESSION.isLoggedIn)
    {
        printf("Anda harus login!\n");
        return;
    }

    printf("Masukkan ID target:\n>> ");
    STARTWORD(USER_INPUT, NULL, NULL);

    char id[128];
    wordToString(&currentWord, id, sizeof(id));

    int a = isPost(id);
    int b = isComment(id);

    if (!a && !b)
    {
        printf("Target %s tidak ditemukan!\n", id);
        return;
    }

    if (a)
    {
        Address p = findPostNode(id);
        if (myStrCmp(INFO(p).Element.post.authorId,
                     DB_SESSION.LoggedUser.userId) == 0)
        {
            printf("Tidak boleh vote post sendiri!\n");
            return;
        }
    }
    else
    {
        int cid = atoi(id);
        Tree *C = findCommentNodeInList(DB_COMMENTS.commentTreeList, cid);
        if (myStrCmp(C->data.authorId,
                     DB_SESSION.LoggedUser.userId) == 0)
        {
            printf("Tidak boleh vote komentar sendiri!\n");
            return;
        }
    }

    Address p = DB_VOTES.voteList;
    int idx = 0;
    Address found = NULL;

    while (p != NULL)
    {
        Vote v = INFO(p).Element.vote;

        if (myStrCmp(v.userId, DB_SESSION.LoggedUser.userId) == 0 &&
            myStrCmp(v.targetId, id) == 0)
        {

            found = p;
            break;
        }

        p = NEXT(p);
        idx++;
    }

    if (myStrCmp(vtype, "UNVOTE") == 0)
    {
        if (found == NULL)
        {
            printf("Anda belum vote.\n");
            return;
        }

        if (myStrCmp(INFO(found).Element.vote.voteType, "UP") == 0)
        {
            undoUpvote(id, a);
        }
        else
        {
            undoDownvote(id, a);
        }

        ElType del;
        deleteAt(&DB_VOTES.voteList, idx, &del);
        freeVote(del.Element.vote);

        printf("Vote dicabut!\n");
        return;
    }

    if (found != NULL)
    {
        char *old = INFO(found).Element.vote.voteType;

        if (myStrCmp(old, vtype) == 0)
        {
            printf("Anda sudah memberikan vote yang sama.\n");
            return;
        }

        if (myStrCmp(old, "UP") == 0)
        {
            undoUpvote(id, a);
        }
        else
        {
            undoDownvote(id, a);
        }

        if (myStrCmp(vtype, "UP") == 0)
        {
            applyUpvote(id, a);
        }
        else
        {
            applyDownvote(id, a);
        }

        setVoteType(&INFO(found).Element.vote, (char *)vtype);

        printf("Vote diperbarui!\n");
        return;
    }

    Vote v = makeVote(
        DB_SESSION.LoggedUser.userId,
        a ? "POST" : "COMMENT",
        id,
        (char *)vtype);

    ElType e;
    e.data_type = ENUM_TYPE_VOTE;
    e.Element.vote = v;
    insertLast(&DB_VOTES.voteList, e);

    if (myStrCmp(vtype, "UP") == 0)
    {
        applyUpvote(id, a);
    }
    else
    {
        applyDownvote(id, a);
    }

    printf("Vote dicatat!\n");
}

void handleUpvote()
{
    execVote("UP");
}

void handleDownvote()
{
    execVote("DOWN");
}

void handleUnvote()
{
    execVote("UNVOTE");
}
