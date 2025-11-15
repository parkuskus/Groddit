#ifndef POST_H
#define POST_H

#include "datetime.h"
#include "../ADT List Linier/listlinier.h"

typedef struct Post {
    char* post_id;
    char* subgroddit_id;
    char* author_id;
    char* title;
    char* content;
    DateTime created_at;
    int upvotes;
    int downvotes;
}Post;


/**
 * Post List menjadi tipe data bentukan yang 
 * menyimpan daftar post selama program berjalan.
 */
typedef struct PostList {
    List post_list;
}PostList;


//=== KONSTRUKTOR ===
/**
 * @brief Membuat tipe data post
 * @param post_id id dari post merupakan increment dari post sebelumnya
 * @param subgroddit_id
 * @param author_id
 * @param title
 * @param content
 * @param created_at
 * @param upvotes
 * @param downvotes
 */
Post makePost (
    char* post_id,
    char* subgroddit_id,
    char* author_id,
    char* title,
    char* content,
    DateTime created_at,
    int upvotes,
    int downvotes
);

#endif