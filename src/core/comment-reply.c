#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "core/comment-reply.h"

boolean isUniqueCommentID(int commentID, CommentList commentList)
{
    if (commentList.commentList->info.data_type == ENUM_TYPE_COMMENT)
    {
        List p = commentList.commentList;
        while (p != NULL)
        {
            if (p->info.Element.comment.commentId == commentID)
                return false;
            p = NEXT(p);
        }
        return true;
    }
    return false;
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

    insertLast(&commentList, newComment);
}

void deleteCommentList(int commentID, CommentList *commentList)
{
    ElType dummyComment;
    List p = commentList->commentList;
    while (p != NULL)
    {
        if (getCommentId(p->info.Element.comment) == commentID || p->info.Element.comment.parentCommentId == commentID)
        {
            deleteFirst(&commentList, &dummyComment);
        }
        p = NEXT(p);
    }
}

void addCommentReply(char *postID, int commentID, User creatorCredential, CommentList *commentList, PostList postList)
{
    printf("Masukkan isi komentar: ");
    STARTWORD(USER_INPUT, NULL, NULL);

    char comment[256];
    Comment commentNew;
    int commentIDNew;
    wordToString(&currentWord, comment, sizeof(comment));
    commentIDNew = generateCommentID(*commentList);

    if (commentID == -1)
    {
        if (isExistPostID(postID, postList))
        {
            printf("Post yang anda masukkan tidak ada!\n");
            printf("Silahkan masukkan Post ID yang valid\n");
        }
        else
        {
            commentNew = makeComment(commentIDNew, postID, creatorCredential.userId, -1, comment, 0, 0);
            addCommentList(commentNew, &commentList);
            printf("Komentar berhasil ditambahkan ke post %s\n", postID);
        }
    }
    else
    {
        if (isExistPostID(postID, postList))
        {
            printf("Post yang anda masukkan tidak ada!\n");
            printf("Silahkan masukkan Post ID yang valid\n");
        }
        else if (!isUniqueCommentID(commentID, *commentList))
        {
            printf("Comment yang anda masukkan tidak ada!\n");
            printf("Silahkan masukkan comment ID yang valid\n");
        }
        else
        {
            commentNew = makeComment(commentIDNew, postID, creatorCredential.userId, commentID, comment, 0, 0);
            addCommentList(commentNew, &commentList);
            printf("Komentar berhasil ditambahkan ke post %s\n", postID);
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
            deleteCommentList(commentID, &commentList);
            printf("Komentar #%d dan semua reply di bawahnya berhasil dihapus.\n", commentID);
        }
    }
}