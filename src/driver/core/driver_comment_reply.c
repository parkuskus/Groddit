#include <stdio.h>
#include <string.h>

#include "header/utils/mesin/mesinkata.h"
#include "header/utils/stringutils.h"
#include "header/core/comment-reply.h"
#include "header/adt/adt-sederhana/adt-sederhana.h"

// This driver creates minimal PostList and CommentList structures,
// then allows the user to test addCommentReply and deleteCommentReply interactively.

/*
run the following command to test comment_reply.c

gcc -I src -I src/header -o driver_comment_reply.exe \
  $(find src -type f -name "*.c" ! -name "*driver*.c" ! -name "main.c") \
  src/driver/core/driver_comment_reply.c
./driver_comment_reply.exe

*/

int main(void)
{
    printf("DRIVER COMMENT-REPLY\n");
    printf("This driver will let you test addCommentReply and deleteCommentReply.\n");
    printf("You will be prompted to enter comment text when adding.\n\n");

    // Prepare a dummy PostList with one post so post ID checks can succeed
    PostList posts;
    posts.postList = NULL;

    // Create one sample post with ID "P001"
    DateTime dt = getTimeNow();
    Post p = makePost("P001", "sub1", "USER1", "Sample", "Sample post for testing", dt, 0, 0);
    ElType ePost;
    ePost.data_type = ENUM_TYPE_POST;
    ePost.Element.post = p;
    insertLast(&posts.postList, ePost);

    // Additional sample posts
    Post p2 = makePost("P002", "sub2", "USER2", "Another", "Second sample post", dt, 1, 0);
    ElType ePost2;
    ePost2.data_type = ENUM_TYPE_POST;
    ePost2.Element.post = p2;
    insertLast(&posts.postList, ePost2);

    Post p3 = makePost("P003", "sub1", "USER3", "More", "Third sample post content", dt, 2, 0);
    ElType ePost3;
    ePost3.data_type = ENUM_TYPE_POST;
    ePost3.Element.post = p3;
    insertLast(&posts.postList, ePost3);

    Post p4 = makePost("P004", "sub3", "USER4", "Final", "Fourth sample post", dt, 0, 0);
    ElType ePost4;
    ePost4.data_type = ENUM_TYPE_POST;
    ePost4.Element.post = p4;
    insertLast(&posts.postList, ePost4);

    // Prepare an empty CommentList
    CommentList comments;
    comments.commentList = NULL;

    // Pre-populate comments for testing
    // Three top-level comments and one reply
    Comment cm1 = makeComment(1, "P001", "USER1", -1, "Nice post!", 0, 0);
    addCommentList(cm1, &comments);
    Comment cm2 = makeComment(2, "P001", "USER2", -1, "I agree", 0, 0);
    addCommentList(cm2, &comments);
    Comment cm3 = makeComment(3, "P001", "USER3", -1, "Interesting read", 0, 0);
    addCommentList(cm3, &comments);
    // reply to comment #1
    Comment cm4 = makeComment(4, "P001", "USER2", 1, "Thanks!", 0, 0);
    addCommentList(cm4, &comments);

    // Prepare a test user
    User u = makeuser("USER1", "tester", "password", 0, dt);

    /*************** Automated tests ****************/
    printf("\n=== Automated tests ===\n");

    // Test 1: non-author (USER1) tries to delete comment #2 (author USER2)
    printf("Test 1: non-author (USER1) attempts to delete comment #2 (expect rejection)\n");
    deleteCommentReply("P001", 2, u, &comments, posts);

    // Test 2: author (USER2) deletes their own comment #2
    User u2 = makeuser("USER2", "user2", "pwd", 0, dt);
    printf("Test 2: author (USER2) deletes comment #2 (expect success)\n");
    deleteCommentReply("P001", 2, u2, &comments, posts);

    // Show comments after test 2
    printf("After Test 2, comments:\n");
    List pnode_after = comments.commentList;
    while (pnode_after != NULL)
    {
        Comment c = pnode_after->info.Element.comment;
        printf("  #%d post=%s author=%s parent=%d text=%s\n",
               c.commentId, c.postId, c.authorId, c.parentCommentId, c.content);
        pnode_after = NEXT(pnode_after);
    }

    // Test 3: cascading delete — USER1 deletes comment #1 which has reply #4
    printf("Test 3: cascading delete by USER1 on comment #1 (expect #1 and its replies removed)\n");
    deleteCommentReply("P001", 1, u, &comments, posts);
    printf("After Test 3, comments:\n");
    pnode_after = comments.commentList;
    while (pnode_after != NULL)
    {
        Comment c = pnode_after->info.Element.comment;
        printf("  #%d post=%s author=%s parent=%d text=%s\n",
               c.commentId, c.postId, c.authorId, c.parentCommentId, c.content);
        pnode_after = NEXT(pnode_after);
    }

    printf("=== End automated tests ===\n\n");

    printf("Available commands:\n");
    printf("  COMMENT <POST_ID> <COMMENT_ID>    - add comment (use -1 for new top-level comment)\n");
    printf("  DELETE_COMMENT <POST_ID> <COMMENT_ID> - delete a comment and its replies\n");
    printf("  list               - list all comments\n");
    printf("  quit               - exit driver\n\n");

    while (1)
    {
        printf(">> ");
        STARTWORD(USER_INPUT, NULL, NULL);
        if (EndWord)
            continue;

        char cmd[64];
        wordToString(&currentWord, cmd, sizeof(cmd));

        toUpperStr(cmd);
        if (myStrCmp(cmd, "COMMENT") == 0)
        {
            // read postID and commentID
            ADVWORD();
            char postID[64];
            wordToString(&currentWord, postID, sizeof(postID));
            ADVWORD();
            char cidStr[32];
            wordToString(&currentWord, cidStr, sizeof(cidStr));
            int cid = atoi(cidStr);
            addCommentReply(postID, cid, u, &comments, posts);
            if (cid == -1)
            {
                printf("Pengguna menambahkan komentar pada sebuah post.\n");
            }
            else
            {
                printf("Pengguna menambahkan komentar pada komentar lain.\n");
            }
        }
        else if (myStrCmp(cmd, "DELETE_COMMENT") == 0)
        {
            ADVWORD();
            char postID[64];
            wordToString(&currentWord, postID, sizeof(postID));
            ADVWORD();
            char idStr[32];
            wordToString(&currentWord, idStr, sizeof(idStr));
            int cid = atoi(idStr);
            // check existence of comment before calling delete
            boolean exists = false;
            List scan = comments.commentList;
            while (scan != NULL)
            {
                if (scan->info.Element.comment.commentId == cid)
                {
                    exists = true;
                    break;
                }
                scan = NEXT(scan);
            }
            deleteCommentReply(postID, cid, u, &comments, posts);
            if (!exists)
            {
                printf("Pengguna mencoba menghapus komentar yang tidak ada.\n");
            }
        }
        else if (myStrCmp(cmd, "LIST") == 0)
        {
            // Iterate comments and print basic info
            List pnode = comments.commentList;
            if (pnode == NULL)
            {
                printf("(no comments)\n");
            }
            else
            {
                printf("Comments:\n");
                while (pnode != NULL)
                {
                    Comment c = pnode->info.Element.comment;
                    printf("  #%d post=%s author=%s parent=%d text=%s\n",
                           c.commentId, c.postId, c.authorId, c.parentCommentId, c.content);
                    pnode = NEXT(pnode);
                }
            }
        }
        else if (myStrCmp(cmd, "QUIT") == 0)
        {
            break;
        }
        else
        {
            printf("Unknown command: %s\n", cmd);
        }
    }

    return 0;
}
