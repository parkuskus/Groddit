#include <stdio.h>
#include <stdlib.h>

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


static Address findPostById(const char *postId) {
    Address p = DB_POSTS.postList;

    while (p != NULL) {
        if (myStrCmp(INFO(p).Element.post.postId, (char *) postId) == 0) {
            return p;
        }
        p = NEXT(p);
    }

    return NULL;
}

static Address findCommentById(const char *commentId) {
    Address p = DB_COMMENTS.commentList;

    while (p != NULL) {
        char buf[32];
        snprintf(buf, sizeof(buf), "%d", INFO(p).Element.comment.commentId);

        if (myStrCmp(buf, (char *) commentId) == 0) {
            return p;
        }
        p = NEXT(p);
    }

    return NULL;
}

static Address findUserById(const char *userId) {
    Address p = DB_USERS.userList;

    while (p != NULL) {
        if (myStrCmp(INFO(p).Element.user.userId, (char *) userId) == 0) {
            return p;
        }
        p = NEXT(p);
    }

    return NULL;
}

static int findVoteIndex(const char *userId,
                         const char *targetId,
                         Address *outNode) {

    Address p = DB_VOTES.voteList;
    int idx = 0;

    while (p != NULL) {
        Vote v = INFO(p).Element.vote;

        if (myStrCmp(v.userId, (char *) userId) == 0 &&
            myStrCmp(v.targetId, (char *) targetId) == 0) {

            if (outNode != NULL) {
                *outNode = p;
            }

            return idx;
        }

        p = NEXT(p);
        idx++;
    }

    if (outNode != NULL) {
        *outNode = NULL;
    }

    return -1;
}

static void applyUpvote(const char *targetId) {
    Address post = findPostById(targetId);

    if (post != NULL) {
        INFO(post).Element.post.upvotes++;

        Address author = findUserById(INFO(post).Element.post.authorId);
        if (author != NULL) {
            INFO(author).Element.user.karma++;
        }

        return;
    }

    Address comment = findCommentById(targetId);

    if (comment != NULL) {
        INFO(comment).Element.comment.upvotes++;

        Address author = findUserById(INFO(comment).Element.comment.authorId);
        if (author != NULL) {
            INFO(author).Element.user.karma++;
        }
    }
}

static void applyDownvote(const char *targetId) {
    Address post = findPostById(targetId);

    if (post != NULL) {
        INFO(post).Element.post.downvotes++;

        Address author = findUserById(INFO(post).Element.post.authorId);
        if (author != NULL) {
            INFO(author).Element.user.karma--;
        }

        return;
    }

    Address comment = findCommentById(targetId);

    if (comment != NULL) {
        INFO(comment).Element.comment.downvotes++;

        Address author = findUserById(INFO(comment).Element.comment.authorId);
        if (author != NULL) {
            INFO(author).Element.user.karma--;
        }
    }
}

static void undoUpvote(const char *targetId) {
    Address post = findPostById(targetId);

    if (post != NULL) {
        if (INFO(post).Element.post.upvotes > 0) {
            INFO(post).Element.post.upvotes--;
        }

        Address author = findUserById(INFO(post).Element.post.authorId);
        if (author != NULL) {
            INFO(author).Element.user.karma--;
        }

        return;
    }

    Address comment = findCommentById(targetId);

    if (comment != NULL) {
        if (INFO(comment).Element.comment.upvotes > 0) {
            INFO(comment).Element.comment.upvotes--;
        }

        Address author = findUserById(INFO(comment).Element.comment.authorId);
        if (author != NULL) {
            INFO(author).Element.user.karma--;
        }
    }
}

static void undoDownvote(const char *targetId) {
    Address post = findPostById(targetId);

    if (post != NULL) {
        if (INFO(post).Element.post.downvotes > 0) {
            INFO(post).Element.post.downvotes--;
        }

        Address author = findUserById(INFO(post).Element.post.authorId);
        if (author != NULL) {
            INFO(author).Element.user.karma++;
        }

        return;
    }

    Address comment = findCommentById(targetId);

    if (comment != NULL) {
        if (INFO(comment).Element.comment.downvotes > 0) {
            INFO(comment).Element.comment.downvotes--;
        }

        Address author = findUserById(INFO(comment).Element.comment.authorId);
        if (author != NULL) {
            INFO(author).Element.user.karma++;
        }
    }
}

static void execVote(const char *type) {
    if (!DB_SESSION.isLoggedIn) {
        printf("Anda harus login untuk melakukan voting!\n");
        return;
    }

    printf("Masukkan ID target:\n");
    STARTWORD(USER_INPUT, NULL, NULL);

    char targetId[256];
    wordToString(&currentWord, targetId, sizeof(targetId));

    Address post    = findPostById(targetId);
    Address comment = findCommentById(targetId);

    if (post == NULL && comment == NULL) {
        printf("Target %s tidak ditemukan.\n", targetId);
        return;
    }

    const char *targetType = (post != NULL ? "POST" : "COMMENT");
    const char *userId     = DB_SESSION.LoggedUser.userId;

    Address node = NULL;
    int idx = findVoteIndex(userId, targetId, &node);

    if (myStrCmp(type, "UNVOTE") == 0) {
        if (idx == -1) {
            printf("Anda belum memberikan vote pada target ini.\n");
            return;
        }

        Vote v = INFO(node).Element.vote;

        if (myStrCmp(v.voteType, "UP") == 0) {
            undoUpvote(targetId);
        } else {
            undoDownvote(targetId);
        }

        ElType removed;
        deleteAt(&DB_VOTES.voteList, idx, &removed);
        freeVote(removed.Element.vote);

        printf("Vote berhasil dicabut.\n");
        return;
    }

    if (idx != -1) {
        Vote *v = &INFO(node).Element.vote;

        if (myStrCmp(v->voteType, (char *) type) == 0) {
            printf("Anda sudah memberikan vote yang sama.\n");
            return;
        }

        if (myStrCmp(v->voteType, "UP") == 0) {
            undoUpvote(targetId);
        } else {
            undoDownvote(targetId);
        }

        if (myStrCmp(type, "UP") == 0) {
            applyUpvote(targetId);
        } else {
            applyDownvote(targetId);
        }

        setVoteType(v, (char *) type);

        printf("Vote berhasil diperbarui!\n");
        return;
    }

    Vote vnew = makeVote((char *) userId,
                         (char *) targetType,
                         (char *) targetId,
                         (char *) type);

    ElType e;
    e.data_type = ENUM_TYPE_VOTE;
    e.Element.vote = vnew;

    insertLast(&DB_VOTES.voteList, e);

    if (myStrCmp(type, "UP") == 0) {
        applyUpvote(targetId);
    } else {
        applyDownvote(targetId);
    }

    printf("Vote berhasil dicatat!\n");
}

void handleUpvote() {
    execVote("UP");
}

void handleDownvote() {
    execVote("DOWN");
}

void handleUnvote() {
    execVote("UNVOTE");
}
