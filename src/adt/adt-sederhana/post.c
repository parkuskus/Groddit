#include "../../header/adt/adt-sederhana/post.h"
#include <stdlib.h>
#include <stdio.h>

int str_length(const char *s)
{
    int len = 0;
    while (s[len] != '\0')
        len++;
    return len;
}

void str_copy(char *dest, const char *src)
{
    int i = 0;
    while (src[i] != '\0')
    {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

//=== KONSTRUKTOR ===

Post makePost(
    char *postId,
    char *subgrodditId,
    char *authorId,
    char *title,
    char *content,
    DateTime createdAt,
    int upvotes,
    int downvotes)
{
    Post newPost;
    int len;

    // postId
    len = str_length(postId);
    newPost.postId = malloc(len + 1);
    str_copy(newPost.postId, postId);

    // subgrodditId
    len = str_length(subgrodditId);
    newPost.subgrodditId = malloc(len + 1);
    str_copy(newPost.subgrodditId, subgrodditId);

    // authorId
    len = str_length(authorId);
    newPost.authorId = malloc(len + 1);
    str_copy(newPost.authorId, authorId);

    // title
    len = str_length(title);
    newPost.title = malloc(len + 1);
    str_copy(newPost.title, title);

    // content
    len = str_length(content);
    newPost.content = malloc(len + 1);
    str_copy(newPost.content, content);

    newPost.createdAt = createdAt;
    newPost.upvotes = upvotes;
    newPost.downvotes = downvotes;

    return newPost;
}

//=== GETTER ===

char *getPostId(Post post)
{
    return post.postId;
}

char *getPostSubgrodditId(Post post)
{
    return post.subgrodditId;
}

char *getPostAuthorId(Post post)
{
    return post.authorId;
}

char *getPostTitle(Post post)
{
    return post.title;
}

char *getPostContent(Post post)
{
    return post.content;
}

DateTime getPostCreatedAt(Post post)
{
    return post.createdAt;
}

int getPostUpvote(Post post)
{
    return post.upvotes;
}

int getPostDownvote(Post post)
{
    return post.downvotes;
}

//=== OPERATION ===
void displayPost(Post post)
{
    printf("Post ID        : %s\n", post.postId);
    printf("Subgroddit ID  : %s\n", post.subgrodditId);
    printf("Author ID      : %s\n", post.authorId);
    printf("Title          : %s\n", post.title);
    printf("Content        : %s\n", post.content);

    printf("Created At     : ");
    displayDateTime(post.createdAt);

    printf("Upvotes        : %d\n", post.upvotes);
    printf("Downvotes      : %d\n", post.downvotes);
}

void freePost(Post post)
{
    free(post.postId);
    free(post.subgrodditId);
    free(post.authorId);
    free(post.title);
    free(post.content);
}
