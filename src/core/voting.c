#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "header/core/voting.h"
#include "header/core/database.h"
#include "header/utils/mesin/mesinkata.h"
#include "header/utils/stringutils.h"
#include "header/utils/wordutils.h"

#include "header/adt/adt-sederhana/user.h"
#include "header/adt/adt-sederhana/post.h"
#include "header/adt/adt-sederhana/comment.h"
#include "header/adt/adt-sederhana/vote.h"
#include "header/adt/adt-list-linier/list-linier.h"

static Address findPostById(const char *postId)
{
    Address p = DB_POSTS.postList;
    while (p != NULL)
    {
        if (myStrCmp(INFO(p).Element.post.postId, postId) == 0)
        {
            return p;
        }
        p = NEXT(p);
    }
    return NULL;
}

static Address findCommentById(const char *commentIdStr)
{
    int id = atoi(commentIdStr);
    Address p = DB_COMMENTS.commentList;
    while (p != NULL)
    {
        if (INFO(p).Element.comment.commentId == id)
        {
            return p;
        }
        p = NEXT(p);
    }
    return NULL;
}

static Address findUserById(const char *userId)
{
    Address p = DB_USERS.userList;
    while (p != NULL)
    {
        if (myStrCmp(INFO(p).Element.user.userId, userId) == 0)
        {
            return p;
        }
        p = NEXT(p);
    }
    return NULL;
}

static int findVoteIndex(const char *userId, const char *targetId, Address *outNode)
{
    Address p = DB_VOTES.voteList;
    int idx = 0;
    while (p != NULL)
    {
        Vote v = INFO(p).Element.vote;
        if (myStrCmp(v.userId, userId) == 0 && myStrCmp(v.targetId, targetId) == 0)
        {
            if (outNode != NULL)
            {
                *outNode = p;
            }
            return idx;
        }
        p = NEXT(p);
        idx++;
    }
    if (outNode != NULL)
    {
        *outNode = NULL;
    }
    return -1;
}

static void applyUpvoteToTarget(const char *targetId)
{
    Address p = findPostById(targetId);
    if (p != NULL)
    {
        INFO(p).Element.post.upvotes++;
        Address a = findUserById(INFO(p).Element.post.authorId);
        if (a != NULL)
        {
            INFO(a).Element.user.karma++;
        }
        return;
    }

    Address c = findCommentById(targetId);
    if (c != NULL)
    {
        INFO(c).Element.comment.upvotes++;
        Address a = findUserById(INFO(c).Element.comment.authorId);
        if (a != NULL)
        {
            INFO(a).Element.user.karma++;
        }
    }
}

static void applyDownvoteToTarget(const char *targetId)
{
    Address p = findPostById(targetId);
    if (p != NULL)
    {
        INFO(p).Element.post.downvotes++;
        Address a = findUserById(INFO(p).Element.post.authorId);
        if (a != NULL)
        {
            INFO(a).Element.user.karma--;
        }
        return;
    }

    Address c = findCommentById(targetId);
    if (c != NULL)
    {
        INFO(c).Element.comment.downvotes++;
        Address a = findUserById(INFO(c).Element.comment.authorId);
        if (a != NULL)
        {
            INFO(a).Element.user.karma--;
        }
    }
}

static void undoUpvoteOnTarget(const char *targetId)
{
    Address p = findPostById(targetId);
    if (p != NULL)
    {
        if (INFO(p).Element.post.upvotes > 0)
        {
            INFO(p).Element.post.upvotes--;
        }
        Address a = findUserById(INFO(p).Element.post.authorId);
        if (a != NULL)
        {
            INFO(a).Element.user.karma--;
        }
        return;
    }

    Address c = findCommentById(targetId);
    if (c != NULL)
    {
        if (INFO(c).Element.comment.upvotes > 0)
        {
            INFO(c).Element.comment.upvotes--;
        }
        Address a = findUserById(INFO(c).Element.comment.authorId);
        if (a != NULL)
        {
            INFO(a).Element.user.karma--;
        }
    }
}

static void undoDownvoteOnTarget(const char *targetId)
{
    Address p = findPostById(targetId);
    if (p != NULL)
    {
        if (INFO(p).Element.post.downvotes > 0)
        {
            INFO(p).Element.post.downvotes--;
        }
        Address a = findUserById(INFO(p).Element.post.authorId);
        if (a != NULL)
        {
            INFO(a).Element.user.karma++;
        }
        return;
    }

    Address c = findCommentById(targetId);
    if (c != NULL)
    {
        if (INFO(c).Element.comment.downvotes > 0)
        {
            INFO(c).Element.comment.downvotes--;
        }
        Address a = findUserById(INFO(c).Element.comment.authorId);
        if (a != NULL)
        {
            INFO(a).Element.user.karma++;
        }
    }
}

static void execVote(const char *type)
{
    if (!DB_SESSION.isLoggedIn)
    {
        printf("Anda harus login untuk melakukan voting!\n");
        return;
    }

    printf("Masukkan ID target:\n");
    STARTWORD(USER_INPUT, NULL, NULL);

    char targetId[256];
    wordToString(&currentWord, targetId, sizeof(targetId));

    Address postNode = findPostById(targetId);
    Address commentNode = findCommentById(targetId);

    if (postNode == NULL && commentNode == NULL)
    {
        printf("Target %s tidak ditemukan.\n", targetId);
        return;
    }

    const char *userId = DB_SESSION.LoggedUser.userId;
    if (postNode != NULL)
    {
        if (myStrCmp(INFO(postNode).Element.post.authorId, userId) == 0)
        {
            printf("Anda tidak dapat memberikan vote pada konten milik Anda sendiri!\n");
            return;
        }
    }
    else 
    {
        if (myStrCmp(INFO(commentNode).Element.comment.authorId, userId) == 0)
        {
            printf("Anda tidak dapat memberikan vote pada konten milik Anda sendiri!\n");
            return;
        }
    }

    Address voteNode = NULL;
    int idx = findVoteIndex(userId, targetId, &voteNode);

    if (myStrCmp(type, "UNVOTE") == 0)
    {
        if (idx == -1)
        {
            printf("Anda belum memberikan vote pada target ini.\n");
            return;
        }

        Vote v = INFO(voteNode).Element.vote;
        if (myStrCmp(v.voteType, "UP") == 0)
        {
            undoUpvoteOnTarget(targetId);
        }
        else
        {
            undoDownvoteOnTarget(targetId);
        }

        ElType removed;
        deleteAt(&DB_VOTES.voteList, idx, &removed);
        freeVote(removed.Element.vote);

        printf("Vote berhasil dicabut.\n");
        return;
    }

    if (idx != -1)
    {
        Vote *existing = &INFO(voteNode).Element.vote;

        if (myStrCmp(existing->voteType, (char *) type) == 0)
        {
            printf("Anda sudah memberikan vote yang sama.\n");
            return;
        }

        if (myStrCmp(existing->voteType, "UP") == 0)
        {
            undoUpvoteOnTarget(targetId);
        }
        else
        {
            undoDownvoteOnTarget(targetId);
        }

        if (myStrCmp(type, "UP") == 0)
        {
            applyUpvoteToTarget(targetId);
        }
        else
        {
            applyDownvoteToTarget(targetId);
        }

        setVoteType(existing, (char *) type);
        printf("Vote berhasil diperbarui!\n");
        return;
    }

    Vote vnew = makeVote((char *) userId, (char *) (postNode != NULL ? "POST" : "COMMENT"), (char *) targetId, (char *) type);
    ElType e;
    e.data_type = ENUM_TYPE_VOTE;
    e.Element.vote = vnew;
    insertLast(&DB_VOTES.voteList, e);

    if (myStrCmp(type, "UP") == 0)
    {
        applyUpvoteToTarget(targetId);
    }
    else
    {
        applyDownvoteToTarget(targetId);
    }

    printf("Vote berhasil dicatat!\n");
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
