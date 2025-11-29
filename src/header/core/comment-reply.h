#ifndef COMMENT_REPLY_H
#define COMMENT_REPLY_H
#include <stdio.h>
#include <stdlib.h>
#include "adt/adt-sederhana/adt-sederhana.h"
#include "adt/adt-list-linier/list-linier.h"
#include "adt/adt-tree/adt-tree.h"
#include "utils/mesin/mesinkata.h"
#include "utils/wordutils.h"

/**
 * *@brief Mengecek apakah sebuah commentId sudah diambil oleh sebuah komentar pada CommentList
 * @param commentID
 * @param CommentList
 */
boolean isUniqueCommentID(int commentID, Tree *commentTree);

/**
 * @brief Mengenerate sebuah commentID yang dijamin unik dengan commentID >= 1.
 * @param commentList
 */

int generateCommentID(Tree *commentTree);

/**
 * @brief Menambahkan sebuah comment ke dalam CommentList.
 * @param commentList
 * @param commentNew
 */
void addCommentList(Comment commentNew, Tree **commentTree);

/**
 * @brief Menghapus komentar (dan reply-nya) dari CommentList berdasarkan commentID
 */
void deleteCommentList(int commentID, Tree **commentTree);

/**
 * @brief Menghapus semua komentar yang terkait dengan postID tertentu
 */
void deleteCommentsByPostId(char *postID, Tree **commentTree);

/**
 * @brief Menghapus komentar (atau menolak jika post/comment tidak valid)
 */
void deleteCommentReply(char *postID, int commentID, User creatorCredential, Tree **commentTree, PostList postList);

/**
 * @brief Menambahkan sebuah comment terhadap suatu post (jika commentID = -1) ATAU menambahkan sebuah reply terhadap suatu komentar (jika commentID != -1 dan komentar ada).
 * @param postID
 * @param commentID
 * @param creatorCredential
 * @param commentList
 * @param postList
 */
void addCommentReply(char *postID, int commentID, User creatorCredential, Tree **commentTree, PostList postList);
#endif