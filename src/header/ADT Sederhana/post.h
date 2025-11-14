#ifndef POST_H
#define POST_H

#include "datetime.h"

typedef struct Post {
    int post_id;
    int subgroddit_id;
    int author_id;
    char* title;
    char* content;
    DateTime created_at;
    int upvotes;
    int downvotes;
}Post;

#endif