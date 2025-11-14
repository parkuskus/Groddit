#ifndef POST_H
#define POST_H

typedef struct Post {
    int post_id;
    int subgroddit_id;
    int author_id;
    char* title;
    char* content;
    // created_at (datetime)
    int upvotes;
    int downvotes;
}Post;

#endif