#ifndef COMMENT_H
#define COMMENT_H

#include "../adt-list-linier/list-linier.h"

typedef struct Comment
{
    int comment_id;
    char *post_id;
    char *author_id;
    int parent_comment_id;
    char *content;
    int upvotes;
    int downvotes;
} Comment;

/**
 * Comment List menjadi tipe data bentukan yang
 * menyimpan daftar komentar selama program berjalan.
 */
typedef struct CommentList
{
    List comment_list;
} CommentList;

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
Comment makeComment(
    int comment_id,
    char *post_id,
    char *author_id,
    int parent_comment_id,
    char *content,
    int upvotes,
    int downvotes);

//=== GETTER ===
/**
 * @brief Mengambil elemen CommentId dari tipe bentukan Comment
 * @param comment
 */
int getCommentId(Comment comment);

/**
 * @brief Mengambil elemen post_id dari tipe bentukan Comment
 * @param comment
 */
char* getCommentPostId(Comment comment);

/**
 * @brief Mengambil elemen author_id dari tipe bentukan Comment
 * @param comment
 */
char* getCommentAuthorId(Comment comment);

/**
 * @brief Mengambil elemen parent_comment_id dari tipe bentukan Comment
 * @param comment
 */
char* getParentCommentId(Comment comment);

/**
 * @brief Mengambil elemen content dari tipe bentukan Comment
 * @param comment
 */
char* getCommentContent(Comment comment);

/**
 * @brief Mengambil elemen upvote dari tipe bentukan Comment
 * @param comment
 */
int getCommentUpvote(Comment comment);

/**
 * @brief Mengambil elemen downvote dari tipe bentukan Comment
 * @param comment
 */
int getCommentDownvote(Comment comment);

//=== SETTER ===
/*Karena operasi yang dilakukan pada comment hanya mencakup pada melihat, membuat, dan menghapus
  (tidak termasuk mengedit), maka tidak ada setter pada tipe bentukan ini*/

//=== OPERATION ===
/**
 * @brief Menampilkan setiap elemen tipe bentukan
 * @param comment
 */
void displayComment (Comment comment);

/**
 * @brief Memebebaskan memori komentar pada saat komentar dihapus
 * @param comment
 */
void freeComment(Comment* comment);



#endif