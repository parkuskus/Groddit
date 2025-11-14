#ifndef COMMENT_H
#define COMMENT_H

typedef struct Comment {
    int comment_id;
    int post_id;
    int author_id;
    int parent_comment_id;
    char* content;
    int upvotes;
    int downvotes;
}Comment;


//=== KONSTRUKTOR ===
/**
 * @brief Konstruktf dari tipe bentukan user
 * @param comment_id
 * @param post_id
 * @param author_id
 * @param parent_comment_id
 * @param content
 * @param upvotes
 * @param downvotes
 */
Comment makeComment (
    int comment_id,
    int post_id,
    int author_id,
    int parent_comment_id,
    char* content,
    int upvotes,
    int downvotes
);

#endif