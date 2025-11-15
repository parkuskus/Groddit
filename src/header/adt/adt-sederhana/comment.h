#ifndef COMMENT_H
#define COMMENT_H

#include "../adt-list-linier/listlinier.h"

typedef struct Comment {
    int comment_id;
    char* post_id;
    char* author_id;
    int parent_comment_id;
    char* content;
    int upvotes;
    int downvotes;
}Comment;

/**
 * Comment List menjadi tipe data bentukan yang 
 * menyimpan daftar komentar selama program berjalan.
 */
typedef struct CommentList {
    List comment_list;
}CommentList;


//=== KONSTRUKTOR ===
/**
 * @brief Konstruktf dari tipe bentukan user
 * @param comment_id urutan dari pembuatan komentar di dalam post
 * @param post_id
 * @param author_id
 * @param parent_comment_id jika parent_comment_id adalah -1, maka komentar tersebut bukanlah komentar dari sebuat komentar
 * @param content
 * @param upvotes
 * @param downvotes
 */
Comment makeComment (
    int comment_id,
    char* post_id,
    char* author_id,
    int parent_comment_id,
    char* content,
    int upvotes,
    int downvotes
);

#endif