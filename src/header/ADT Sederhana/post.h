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


//=== KONSTRUKTOR ===
/**
 * @brief Membuat tipe data post
 * @param post_id
 * @param subgroddit_id
 * @param author_id
 * @param title
 * @param content
 * @param created_at
 * @param upvotes
 * @param downvotes
 */
Post makePost (
    int post_id,
    int subgroddit_id,
    int author_id,
    char* title,
    char* content,
    DateTime created_at,
    int upvotes,
    int downvotes
);

#endif