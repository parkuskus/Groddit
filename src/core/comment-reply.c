#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "core/comment-reply.h"

boolean isUniqueCommentID(int commentID, CommentList commentList)
{
    List p = commentList.commentList;
    while (p != NULL)
    {
        if (p->info.data_type == ENUM_TYPE_COMMENT && p->info.Element.comment.commentId == commentID)
            return false;
        p = NEXT(p);
    }
    return true;
}

boolean isExistPostID(char *postID, PostList p)
{
    List l = p.postList;
    while (l != NULL)
    {
        if (strcmp(l->info.Element.post.postId, postID) == 0)
            return true;
        l = NEXT(l);
    }
    return false;
}

int generateCommentID(CommentList commentList)
{
    static int commentID = 1;
    if (isUniqueCommentID(commentID, commentList))
    {
        return commentID;
    }
    while (!isUniqueCommentID(commentID, commentList))
    {
        commentID++;
    }

    return commentID;
}

void addCommentList(Comment commentNew, CommentList *commentList)
{
    ElType newComment;
    newComment.data_type = ENUM_TYPE_COMMENT;
    newComment.Element.comment = commentNew;

    /* insertLast expects a List* (Address*). The CommentList struct
       stores the actual List in its member 'commentList', so pass
       its address. */
    insertLast(&commentList->commentList, newComment);
}

boolean isParentIDinRemoveList(List removeList, Comment c)
{
    List p = removeList;
    while (p != NULL)
    {
        if (c.parentCommentId == p->info.Element.num)
        {
            return true;
        }
        p = NEXT(p);
    }
    return false;
}

void deleteCommentList(int commentID, CommentList *commentList)
{
    /* Build a set of comment IDs to remove (cascading): start with commentID,
       then add any comment whose parentCommentId is in the set, repeat until
       stable. Then remove all nodes with IDs in the set from the linked list,
       freeing their content. */
    if (commentList == NULL || commentList->commentList == NULL)
        return;

    // dynamic array for remove ids
    int *removeIds = NULL;
    int removeCount = 0;

    // add initial id
    removeIds = (int *)malloc(sizeof(int));
    removeIds[0] = commentID;
    removeCount = 1;

    int added = 1;
    while (added)
    {
        added = 0;
        List p = commentList->commentList;
        while (p != NULL)
        {
            int pid = p->info.Element.comment.parentCommentId;
            int cid = p->info.Element.comment.commentId;
            int i;
            int parentFound = 0;
            for (i = 0; i < removeCount; ++i)
            {
                if (removeIds[i] == pid)
                {
                    parentFound = 1;
                    break;
                }
            }
            if (parentFound)
            {
                int already = 0;
                for (i = 0; i < removeCount; ++i)
                    if (removeIds[i] == cid)
                    {
                        already = 1;
                        break;
                    }
                if (!already)
                {
                    removeIds = (int *)realloc(removeIds, sizeof(int) * (removeCount + 1));
                    removeIds[removeCount++] = cid;
                    added = 1;
                }
            }
            p = NEXT(p);
        }
    }

    // Now remove nodes whose commentId is in removeIds
    List p = commentList->commentList;
    List newHead = NULL;
    List tail = NULL;
    while (p != NULL)
    {
        List next = NEXT(p);
        int cid = p->info.Element.comment.commentId;
        int found = 0;
        for (int i = 0; i < removeCount; ++i)
            if (removeIds[i] == cid)
            {
                found = 1;
                break;
            }
        if (found)
        {
            // free comment content and node
            freeComment(&p->info.Element.comment);
            free(p);
        }
        else
        {
            // keep node -> append to new list
            if (newHead == NULL)
            {
                newHead = p;
                tail = p;
                NEXT(tail) = NULL;
            }
            else
            {
                NEXT(tail) = p;
                tail = p;
                NEXT(tail) = NULL;
            }
        }
        p = next;
    }

    commentList->commentList = newHead;
    free(removeIds);
}

void addCommentReply(char *postID, int commentID, User creatorCredential, CommentList *commentList, PostList postList)
{
    printf("Masukkan isi komentar: ");
    STARTWORD(USER_INPUT, NULL, NULL);

    char comment[1024];
    comment[0] = '\0';
    Comment commentNew;
    int commentIDNew;
    // collect words until MARK is reached to allow multi-word comments
    if (!EndWord)
    {
        char buf[256];
        wordToString(&currentWord, buf, sizeof(buf));
        strcpy(comment, buf);
        while (!EndWord)
        {
            ADVWORD();
            if (!EndWord)
            {
                wordToString(&currentWord, buf, sizeof(buf));
                strcat(comment, " ");
                strcat(comment, buf);
            }
        }
    }
    else
    {
        // empty comment
        comment[0] = '\0';
    }
    commentIDNew = generateCommentID(*commentList);

    if (commentID == -1)
    {
        if (!isExistPostID(postID, postList))
        {
            printf("Post yang anda masukkan tidak ada!\n");
            printf("Silahkan masukkan Post ID yang valid\n");
        }
        else
        {
            commentNew = makeComment(commentIDNew, postID, creatorCredential.userId, -1, comment, 0, 0);
            addCommentList(commentNew, commentList);
            printf("Komentar berhasil ditambahkan ke post %s\n", postID);
        }
    }
    else
    {
        if (!isExistPostID(postID, postList))
        {
            printf("Post yang anda masukkan tidak ada!\n");
            printf("Silahkan masukkan Post ID yang valid\n");
        }
        else if (isUniqueCommentID(commentID, *commentList))
        {
            printf("Comment yang anda masukkan tidak ada!\n");
            printf("Silahkan masukkan comment ID yang valid\n");
        }
        else
        {
            // find the parent comment to ensure it exists and belongs to the same post
            List p = commentList->commentList;
            Comment parentComment;
            boolean parentFound = false;
            while (p != NULL)
            {
                if (p->info.Element.comment.commentId == commentID)
                {
                    parentComment = p->info.Element.comment;
                    parentFound = true;
                    break;
                }
                p = NEXT(p);
            }
            if (!parentFound)
            {
                printf("Comment yang anda masukkan tidak ada!\n");
                printf("Silahkan masukkan comment ID yang valid\n");
            }
            else if (strcmp(parentComment.postId, postID) != 0)
            {
                // Parent belongs to a different post — reject
                printf("Parent comment tidak berada pada post yang sama.\n");
                printf("Silahkan gunakan Post ID yang sama dengan parent comment\n");
            }
            else
            {
                // Use parent's postId to guarantee consistency
                commentNew = makeComment(commentIDNew, parentComment.postId, creatorCredential.userId, commentID, comment, 0, 0);
                addCommentList(commentNew, commentList);
                printf("Komentar berhasil ditambahkan ke post %s\n", parentComment.postId);
            }
        }
    }
}

void deleteCommentReply(char *postID, int commentID, User creatorCredential, CommentList *commentList, PostList postList)
{
    // Kasus ketika POST ID yang dimasukkan salah
    if (!isExistPostID(postID, postList))
    {
        printf("Post yang anda masukkan tidak ada!\n");
        printf("Silahkan masukkan Post ID yang valid\n");
    }
    else
    {
        // Kasus ketika CommentID tidak ada
        if (isUniqueCommentID(commentID, *commentList))
        {
            printf("Comment yang anda masukkan tidak ada!\n");
            printf("Silahkan masukkan comment ID yang valid\n");
        }
        else
        {
            // Verify that the requester is the author of the comment
            List p = commentList->commentList;
            Comment target;
            boolean found = false;
            while (p != NULL)
            {
                if (p->info.Element.comment.commentId == commentID)
                {
                    target = p->info.Element.comment;
                    found = true;
                    break;
                }
                p = NEXT(p);
            }
            if (!found)
            {
                printf("Comment yang anda masukkan tidak ada!\n");
                printf("Silahkan masukkan comment ID yang valid\n");
                return;
            }

            if (strcmp(target.authorId, creatorCredential.userId) != 0)
            {
                printf("Anda tidak berhak menghapus komentar ini.\n");
                return;
            }

            deleteCommentList(commentID, commentList);
            printf("Komentar #%d dan semua reply di bawahnya berhasil dihapus.\n", commentID);
        }
    }
}