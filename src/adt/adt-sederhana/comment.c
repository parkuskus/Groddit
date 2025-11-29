#include "adt/adt-sederhana/comment.h"
#include <stdlib.h>
#include <stdio.h>

//=== KONSTRUKTOR ===
Comment makeComment(
    int commentId,
    char *postId,
    char *authorId,
    int parentCommentId,
    char *content,
    int upvotes,
    int downvotes)
{
    Comment c;

    c.commentId = commentId;

    int post_len = str_length(postId);
    c.postId = malloc(post_len + 1);
    str_copy(c.postId, postId);

    int author_len = str_length(authorId);
    c.authorId = malloc(author_len + 1);
    str_copy(c.authorId, authorId);

    int content_len = str_length(content);
    c.content = malloc(content_len + 1);
    str_copy(c.content, content);

    c.parentCommentId = parentCommentId;
    c.upvotes = upvotes;
    c.downvotes = downvotes;

    return c;
}

//=== GETTER ===
int getCommentId(Comment comment)
{
    return comment.commentId;
}

char *getCommentPostId(Comment comment)
{
    return comment.postId;
}

char *getCommentAuthorId(Comment comment)
{
    return comment.authorId;
}

int getParentCommentId(Comment comment) {
    return comment.parentCommentId;
}

char *getCommentContent(Comment comment)
{
    return comment.content;
}

int getCommentUpvote(Comment comment)
{
    return comment.upvotes;
}

int getCommentDownvote(Comment comment)
{
    return comment.downvotes;
}

//=== OPERATION ===
void displayComment(Comment comment)
{
    printf("Comment ID       : %d\n", comment.commentId);
    printf("Post ID          : %s\n", comment.postId);
    printf("Author ID        : %s\n", comment.authorId);

    if (comment.parentCommentId == -1)
        printf("Parent Comment   : (none)\n");
    else
        printf("Parent Comment   : %d\n", comment.parentCommentId);

    printf("Content          : %s\n", comment.content);
    printf("Upvotes          : %d\n", comment.upvotes);
    printf("Downvotes        : %d\n", comment.downvotes);
}

void freeComment(Comment *c)
{
    free(c->postId);
    free(c->authorId);
    free(c->content);
}
