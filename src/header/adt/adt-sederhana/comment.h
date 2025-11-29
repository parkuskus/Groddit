#ifndef COMMENT_H
#define COMMENT_H

#include "utils/string/stringOperation.h"

typedef struct Comment
{
  int commentId;
  char *postId;
  char *authorId;
  int parentCommentId;
  char *content;
  int upvotes;
  int downvotes;
} Comment;

//=== KONSTRUKTOR ===
/**
 * @brief Konstruktf dari tipe bentukan user
 * @param commentId urutan dari pembuatan komentar di dalam post
 * @param postId
 * @param authorId
 * @param parentCommentId jika parentCommentId adalah -1, maka komentar tersebut bukanlah komentar dari sebuat komentar
 * @param content
 * @param upvotes
 * @param downvotes
 */
Comment makeComment(
    int commentId,
    char *postId,
    char *authorId,
    int parentCommentId,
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
 * @brief Mengambil elemen postId dari tipe bentukan Comment
 * @param comment
 */
char *getCommentPostId(Comment comment);

/**
 * @brief Mengambil elemen authorId dari tipe bentukan Comment
 * @param comment
 */
char *getCommentAuthorId(Comment comment);

/**
 * @brief Mengambil elemen parentCommentId dari tipe bentukan Comment
 * @param comment
 */
int getParentCommentId(Comment comment);

/**
 * @brief Mengambil elemen content dari tipe bentukan Comment
 * @param comment
 */
char *getCommentContent(Comment comment);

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
void displayComment(Comment comment);

/**
 * @brief Memebebaskan memori komentar pada saat komentar dihapus
 * @param comment
 */
void freeComment(Comment *comment);

/**
 * *@brief Mengecek apakah sebuah commentId sudah diambil oleh sebuah komentar pada CommentList
 * @param commentId
 * @param CommentList
 */
#endif