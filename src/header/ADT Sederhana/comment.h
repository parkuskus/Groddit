#ifndef USER_H
#define USER_H

typedef struct User {
    int comment_id;
    int post_id;
    int author_id;
    int parent_comment_id;
    char* content;
    int upvotes;
    int downvotes;
}User;

#endif