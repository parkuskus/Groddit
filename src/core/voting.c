#include <stdio.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

static void stripSemicolon(char *s)
{
    int len = myStrLen(s);
    if (len > 0 && s[len - 1] == ';')
    {
        s[len - 1] = '\0';
    }
}

static Address findUserVoteOnTarget(const char *userId, const char *targetId, const char *targetType)
{
    Address p = DB_VOTES.voteList;
    while (p != NULL)
    {
        Vote v = INFO(p).Element.vote;
        if (myStrCmp(v.userId, userId) == 0 && myStrCmp(v.targetId, targetId) == 0 && myStrCmp(v.targetType, targetType) == 0)
        {
            return p;
        }
        p = NEXT(p);
    }
    return NULL;
}

static void handleVoteInline(const char *vtype)
{
    if (!DB_SESSION.isLoggedIn)
    {
        printf("Anda harus login!\n");
        return;
    }

    // read first token (post id)
    STARTWORD(USER_INPUT, NULL, NULL);
    char id1[128];
    wordToString(&currentWord, id1, sizeof(id1));

    int len1 = myStrLen(id1);
    int id1HasSemicolon = (len1 > 0 && id1[len1 - 1] == ';');
    stripSemicolon(id1);

    // If first token ended with semicolon, this is definitely a post-only command.
    char id2[128] = "";
    if (!id1HasSemicolon)
    {
        // try to read second token (maybe comment id)
        STARTWORD(USER_INPUT, NULL, NULL);
        wordToString(&currentWord, id2, sizeof(id2));
        stripSemicolon(id2);
    }

    // Consider it a comment command only when second token is a positive integer
    int isCommentCmd = 0;
    if (myStrLen(id2) > 0 && id2[0] != ';')
    {
        int cidCandidate = atoi(id2);
        if (cidCandidate > 0)
        {
            isCommentCmd = 1;
        }
    }

    if (!isCommentCmd)
    {
        const char *postId = id1;
        Address postNode = findPostNode(postId);
        if (postNode == NULL)
        {
            printf("Post dengan ID %s tidak ditemukan!\n", postId);
            return;
        }

        if (myStrCmp(INFO(postNode).Element.post.authorId, DB_SESSION.LoggedUser.userId) == 0)
        {
            printf("Anda tidak dapat memberikan vote pada post Anda sendiri!\n");
            return;
        }

        Address existing = findUserVoteOnTarget(DB_SESSION.LoggedUser.userId, postId, "POST");

        if (myStrCmp(vtype, "UNVOTE") == 0)
        {
            if (existing == NULL)
            {
                printf("Anda belum memberikan vote pada post [%s].\n", postId);
                return;
            }

            if (myStrCmp(INFO(existing).Element.vote.voteType, "UP") == 0)
                undoUpvote(postId, 1);
            else
                undoDownvote(postId, 1);

            Address p = DB_VOTES.voteList;
            int idx = 0;
            while (p != NULL && p != existing)
            {
                p = NEXT(p);
                idx++;
            }
            ElType del;
            deleteAt(&DB_VOTES.voteList, idx, &del);
            freeVote(del.Element.vote);

            printf("Vote Anda pada post [%s] berhasil dibatalkan.\n", postId);
            return;
        }

        if (existing != NULL)
        {
            if (myStrCmp(INFO(existing).Element.vote.voteType, vtype) == 0)
            {
                printf("Anda sudah memberikan %svote pada post [%s].\n", (myStrCmp(vtype, "UP") == 0) ? "up" : "down", postId);
                return;
            }

            if (myStrCmp(INFO(existing).Element.vote.voteType, "UP") == 0)
                undoUpvote(postId, 1);
            else
                undoDownvote(postId, 1);

            if (myStrCmp(vtype, "UP") == 0)
                applyUpvote(postId, 1);
            else
                applyDownvote(postId, 1);

            setVoteType(&INFO(existing).Element.vote, (char *)vtype);
            printf("Vote Anda pada post [%s] berhasil diubah menjadi %svote.\n", postId, (myStrCmp(vtype, "UP") == 0) ? "up" : "down");
            return;
        }

        Vote v = makeVote(DB_SESSION.LoggedUser.userId, (char *)"POST", (char *)postId, (char *)vtype);
        ElType e;
        e.data_type = ENUM_TYPE_VOTE;
        e.Element.vote = v;
        insertLast(&DB_VOTES.voteList, e);

        if (myStrCmp(vtype, "UP") == 0)
            applyUpvote(postId, 1);
        else
            applyDownvote(postId, 1);

        printf("Anda berhasil memberikan %svote pada post [%s].\n", (myStrCmp(vtype, "UP") == 0) ? "up" : "down", postId);
        return;
    }

    const char *postId = id1;
    int cid = atoi(id2);

    Address postNode = findPostNode(postId);
    if (postNode == NULL)
    {
        printf("Post dengan ID %s tidak ditemukan!\n", postId);
        return;
    }

    Tree *node = findCommentNodeInList(DB_COMMENTS.commentTreeList, cid);
    if (node == NULL || myStrCmp(node->data.postId, postId) != 0)
    {
        printf("Komentar #%d tidak ditemukan pada post [%s]!\n", cid, postId);
        return;
    }

    if (myStrCmp(node->data.authorId, DB_SESSION.LoggedUser.userId) == 0)
    {
        printf("Anda tidak dapat memberikan vote pada komentar Anda sendiri!\n");
        return;
    }

    char cidStr[32];
    snprintf(cidStr, sizeof(cidStr), "%d", cid);

    Address existing = findUserVoteOnTarget(DB_SESSION.LoggedUser.userId, cidStr, "COMMENT");

    if (myStrCmp(vtype, "UNVOTE") == 0)
    {
        if (existing == NULL)
        {
            printf("Anda belum memberikan vote pada komentar #%d di post [%s].\n", cid, postId);
            return;
        }

        if (myStrCmp(INFO(existing).Element.vote.voteType, "UP") == 0)
            undoUpvote(cidStr, 0);
        else
            undoDownvote(cidStr, 0);

        Address p = DB_VOTES.voteList;
        int idx = 0;
        while (p != NULL && p != existing)
        {
            p = NEXT(p);
            idx++;
        }
        ElType del;
        deleteAt(&DB_VOTES.voteList, idx, &del);
        freeVote(del.Element.vote);

        printf("Vote Anda pada komentar #%d di post [%s] berhasil dibatalkan.\n", cid, postId);
        return;
    }

    if (existing != NULL)
    {
        if (myStrCmp(INFO(existing).Element.vote.voteType, vtype) == 0)
        {
            printf("Anda sudah memberikan %svote pada komentar #%d di post [%s].\n", (myStrCmp(vtype, "UP") == 0) ? "up" : "down", cid, postId);
            return;
        }

        if (myStrCmp(INFO(existing).Element.vote.voteType, "UP") == 0)
            undoUpvote(cidStr, 0);
        else
            undoDownvote(cidStr, 0);

        if (myStrCmp(vtype, "UP") == 0)
            applyUpvote(cidStr, 0);
        else
            applyDownvote(cidStr, 0);

        setVoteType(&INFO(existing).Element.vote, (char *)vtype);
        printf("Vote Anda pada komentar #%d di post [%s] berhasil diubah menjadi %svote.\n", cid, postId, (myStrCmp(vtype, "UP") == 0) ? "up" : "down");
        return;
    }

    Vote v = makeVote(DB_SESSION.LoggedUser.userId, (char *)"COMMENT", cidStr, (char *)vtype);
    ElType e;
    e.data_type = ENUM_TYPE_VOTE;
    e.Element.vote = v;
    insertLast(&DB_VOTES.voteList, e);

    if (myStrCmp(vtype, "UP") == 0)
        applyUpvote(cidStr, 0);
    else
        applyDownvote(cidStr, 0);

    printf("Anda berhasil memberikan %svote pada komentar #%d di post [%s].\n", (myStrCmp(vtype, "UP") == 0) ? "up" : "down", cid, postId);
}

void handleUpvote()
{
    handleVoteInline("UP");
}

void handleDownvote()
{
    handleVoteInline("DOWN");
}

void handleUnvote()
{
    handleVoteInline("UNVOTE");
}

// Deterministic handlers for perintah.c (avoid reading extra tokens accidentally)
void handleUpvotePost()
{
    // read only post id
    if (!DB_SESSION.isLoggedIn)
    {
        printf("Anda harus login!\n");
        return;
    }
    STARTWORD(USER_INPUT, NULL, NULL);
    char postId[128];
    wordToString(&currentWord, postId, sizeof(postId));
    stripSemicolon(postId);

    // reuse post branch of handleVoteInline
    const char *vtype = "UP";
    Address postNode = findPostNode(postId);
    if (postNode == NULL)
    {
        printf("Post dengan ID %s tidak ditemukan!\n", postId);
        return;
    }
    if (myStrCmp(INFO(postNode).Element.post.authorId, DB_SESSION.LoggedUser.userId) == 0)
    {
        printf("Anda tidak dapat memberikan vote pada post Anda sendiri!\n");
        return;
    }

    Address existing = findUserVoteOnTarget(DB_SESSION.LoggedUser.userId, postId, "POST");
    if (existing != NULL)
    {
        if (myStrCmp(INFO(existing).Element.vote.voteType, vtype) == 0)
        {
            printf("Anda sudah memberikan upvote pada post [%s].\n", postId);
            return;
        }
        // change vote
        if (myStrCmp(INFO(existing).Element.vote.voteType, "UP") == 0)
            undoUpvote(postId, 1);
        else
            undoDownvote(postId, 1);
        applyUpvote(postId, 1);
        setVoteType(&INFO(existing).Element.vote, "UP");
        printf("Vote Anda pada post [%s] berhasil diubah menjadi upvote.\n", postId);
        return;
    }

    Vote v = makeVote(DB_SESSION.LoggedUser.userId, (char *)"POST", (char *)postId, (char *)"UP");
    ElType e;
    e.data_type = ENUM_TYPE_VOTE;
    e.Element.vote = v;
    insertLast(&DB_VOTES.voteList, e);
    applyUpvote(postId, 1);
    printf("Anda berhasil memberikan upvote pada post [%s].\n", postId);
}

void handleDownvotePost()
{
    if (!DB_SESSION.isLoggedIn)
    {
        printf("Anda harus login!\n");
        return;
    }
    STARTWORD(USER_INPUT, NULL, NULL);
    char postId[128];
    wordToString(&currentWord, postId, sizeof(postId));
    stripSemicolon(postId);

    const char *vtype = "DOWN";
    Address postNode = findPostNode(postId);
    if (postNode == NULL)
    {
        printf("Post dengan ID %s tidak ditemukan!\n", postId);
        return;
    }
    if (myStrCmp(INFO(postNode).Element.post.authorId, DB_SESSION.LoggedUser.userId) == 0)
    {
        printf("Anda tidak dapat memberikan vote pada post Anda sendiri!\n");
        return;
    }

    Address existing = findUserVoteOnTarget(DB_SESSION.LoggedUser.userId, postId, "POST");
    if (existing != NULL)
    {
        if (myStrCmp(INFO(existing).Element.vote.voteType, vtype) == 0)
        {
            printf("Anda sudah memberikan downvote pada post [%s].\n", postId);
            return;
        }
        if (myStrCmp(INFO(existing).Element.vote.voteType, "UP") == 0)
            undoUpvote(postId, 1);
        else
            undoDownvote(postId, 1);
        applyDownvote(postId, 1);
        setVoteType(&INFO(existing).Element.vote, "DOWN");
        printf("Vote Anda pada post [%s] berhasil diubah menjadi downvote.\n", postId);
        return;
    }

    Vote v = makeVote(DB_SESSION.LoggedUser.userId, (char *)"POST", (char *)postId, (char *)"DOWN");
    ElType e;
    e.data_type = ENUM_TYPE_VOTE;
    e.Element.vote = v;
    insertLast(&DB_VOTES.voteList, e);
    applyDownvote(postId, 1);
    printf("Anda berhasil memberikan downvote pada post [%s].\n", postId);
}

void handleUnvotePost()
{
    if (!DB_SESSION.isLoggedIn)
    {
        printf("Anda harus login!\n");
        return;
    }
    STARTWORD(USER_INPUT, NULL, NULL);
    char postId[128];
    wordToString(&currentWord, postId, sizeof(postId));
    stripSemicolon(postId);

    Address postNode = findPostNode(postId);
    if (postNode == NULL)
    {
        printf("Post dengan ID %s tidak ditemukan!\n", postId);
        return;
    }
    Address existing = findUserVoteOnTarget(DB_SESSION.LoggedUser.userId, postId, "POST");
    if (existing == NULL)
    {
        printf("Anda belum memberikan vote pada post [%s].\n", postId);
        return;
    }

    if (myStrCmp(INFO(existing).Element.vote.voteType, "UP") == 0)
        undoUpvote(postId, 1);
    else
        undoDownvote(postId, 1);

    Address p = DB_VOTES.voteList;
    int idx = 0;
    while (p != NULL && p != existing)
    {
        p = NEXT(p);
        idx++;
    }
    ElType del;
    deleteAt(&DB_VOTES.voteList, idx, &del);
    freeVote(del.Element.vote);

    printf("Vote Anda pada post [%s] berhasil dibatalkan.\n", postId);
}

// Comment-specific deterministic handlers
void handleUpvoteComment()
{
    if (!DB_SESSION.isLoggedIn)
    {
        printf("Anda harus login!\n");
        return;
    }
    // read postId then comment id
    STARTWORD(USER_INPUT, NULL, NULL);
    char postId[128];
    wordToString(&currentWord, postId, sizeof(postId));
    stripSemicolon(postId);

    STARTWORD(USER_INPUT, NULL, NULL);
    char cidToken[128];
    wordToString(&currentWord, cidToken, sizeof(cidToken));
    stripSemicolon(cidToken);
    int cid = atoi(cidToken);

    Address postNode = findPostNode(postId);
    if (postNode == NULL)
    {
        printf("Post dengan ID %s tidak ditemukan!\n", postId);
        return;
    }
    Tree *node = findCommentNodeInList(DB_COMMENTS.commentTreeList, cid);
    if (node == NULL || myStrCmp(node->data.postId, postId) != 0)
    {
        printf("Komentar #%d tidak ditemukan pada post [%s]!\n", cid, postId);
        return;
    }
    if (myStrCmp(node->data.authorId, DB_SESSION.LoggedUser.userId) == 0)
    {
        printf("Anda tidak dapat memberikan vote pada komentar Anda sendiri!\n");
        return;
    }

    char cidStr[32];
    snprintf(cidStr, sizeof(cidStr), "%d", cid);
    Address existing = findUserVoteOnTarget(DB_SESSION.LoggedUser.userId, cidStr, "COMMENT");
    if (existing != NULL)
    {
        if (myStrCmp(INFO(existing).Element.vote.voteType, "UP") == 0)
        {
            printf("Anda sudah memberikan upvote pada komentar #%d di post [%s].\n", cid, postId);
            return;
        }
        // change vote
        if (myStrCmp(INFO(existing).Element.vote.voteType, "UP") == 0)
            undoUpvote(cidStr, 0);
        else
            undoDownvote(cidStr, 0);
        applyUpvote(cidStr, 0);
        setVoteType(&INFO(existing).Element.vote, "UP");
        printf("Vote Anda pada komentar #%d di post [%s] berhasil diubah menjadi upvote.\n", cid, postId);
        return;
    }

    Vote v = makeVote(DB_SESSION.LoggedUser.userId, (char *)"COMMENT", cidStr, (char *)"UP");
    ElType e;
    e.data_type = ENUM_TYPE_VOTE;
    e.Element.vote = v;
    insertLast(&DB_VOTES.voteList, e);
    applyUpvote(cidStr, 0);
    printf("Anda berhasil memberikan upvote pada komentar #%d di post [%s].\n", cid, postId);
}

void handleDownvoteComment()
{
    if (!DB_SESSION.isLoggedIn)
    {
        printf("Anda harus login!\n");
        return;
    }
    STARTWORD(USER_INPUT, NULL, NULL);
    char postId[128];
    wordToString(&currentWord, postId, sizeof(postId));
    stripSemicolon(postId);
    STARTWORD(USER_INPUT, NULL, NULL);
    char cidToken[128];
    wordToString(&currentWord, cidToken, sizeof(cidToken));
    stripSemicolon(cidToken);
    int cid = atoi(cidToken);

    Address postNode = findPostNode(postId);
    if (postNode == NULL)
    {
        printf("Post dengan ID %s tidak ditemukan!\n", postId);
        return;
    }
    Tree *node = findCommentNodeInList(DB_COMMENTS.commentTreeList, cid);
    if (node == NULL || myStrCmp(node->data.postId, postId) != 0)
    {
        printf("Komentar #%d tidak ditemukan pada post [%s]!\n", cid, postId);
        return;
    }
    if (myStrCmp(node->data.authorId, DB_SESSION.LoggedUser.userId) == 0)
    {
        printf("Anda tidak dapat memberikan vote pada komentar Anda sendiri!\n");
        return;
    }
    char cidStr[32];
    snprintf(cidStr, sizeof(cidStr), "%d", cid);
    Address existing = findUserVoteOnTarget(DB_SESSION.LoggedUser.userId, cidStr, "COMMENT");
    if (existing != NULL)
    {
        if (myStrCmp(INFO(existing).Element.vote.voteType, "DOWN") == 0)
        {
            printf("Anda sudah memberikan downvote pada komentar #%d di post [%s].\n", cid, postId);
            return;
        }
        if (myStrCmp(INFO(existing).Element.vote.voteType, "UP") == 0)
            undoUpvote(cidStr, 0);
        else
            undoDownvote(cidStr, 0);
        applyDownvote(cidStr, 0);
        setVoteType(&INFO(existing).Element.vote, "DOWN");
        printf("Vote Anda pada komentar #%d di post [%s] berhasil diubah menjadi downvote.\n", cid, postId);
        return;
    }
    Vote v = makeVote(DB_SESSION.LoggedUser.userId, (char *)"COMMENT", cidStr, (char *)"DOWN");
    ElType e;
    e.data_type = ENUM_TYPE_VOTE;
    e.Element.vote = v;
    insertLast(&DB_VOTES.voteList, e);
    applyDownvote(cidStr, 0);
    printf("Anda berhasil memberikan downvote pada komentar #%d di post [%s].\n", cid, postId);
}

void handleUnvoteComment()
{
    if (!DB_SESSION.isLoggedIn)
    {
        printf("Anda harus login!\n");
        return;
    }
    STARTWORD(USER_INPUT, NULL, NULL);
    char postId[128];
    wordToString(&currentWord, postId, sizeof(postId));
    stripSemicolon(postId);
    STARTWORD(USER_INPUT, NULL, NULL);
    char cidToken[128];
    wordToString(&currentWord, cidToken, sizeof(cidToken));
    stripSemicolon(cidToken);
    int cid = atoi(cidToken);

    Address postNode = findPostNode(postId);
    if (postNode == NULL)
    {
        printf("Post dengan ID %s tidak ditemukan!\n", postId);
        return;
    }
    Tree *node = findCommentNodeInList(DB_COMMENTS.commentTreeList, cid);
    if (node == NULL || myStrCmp(node->data.postId, postId) != 0)
    {
        printf("Komentar #%d tidak ditemukan pada post [%s]!\n", cid, postId);
        return;
    }
    char cidStr[32];
    snprintf(cidStr, sizeof(cidStr), "%d", cid);
    Address existing = findUserVoteOnTarget(DB_SESSION.LoggedUser.userId, cidStr, "COMMENT");
    if (existing == NULL)
    {
        printf("Anda belum memberikan vote pada komentar #%d di post [%s].\n", cid, postId);
        return;
    }
    if (myStrCmp(INFO(existing).Element.vote.voteType, "UP") == 0)
        undoUpvote(cidStr, 0);
    else
        undoDownvote(cidStr, 0);
    Address p = DB_VOTES.voteList;
    int idx = 0;
    while (p != NULL && p != existing)
    {
        p = NEXT(p);
        idx++;
    }
    ElType del;
    deleteAt(&DB_VOTES.voteList, idx, &del);
    freeVote(del.Element.vote);
    printf("Vote Anda pada komentar #%d di post [%s] berhasil dibatalkan.\n", cid, postId);
}
