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
boolean isUniqueCommentID(int commentID, List *commentTreeList);

/**
 * @brief Mengenerate sebuah commentID yang dijamin unik dengan commentID >= 1.
 * @param commentList
 */

int generateCommentID(List *commentTreeList, char *postId);

/**
 * @brief Menambahkan sebuah comment ke dalam CommentList.
 * @param commentList
 * @param commentNew
 */
void addCommentList(Comment commentNew, List *commentTreeList);

/**
 * @brief Menghapus komentar (dan reply-nya) dari CommentList berdasarkan commentID
 */
void deleteCommentList(int commentID, List *commentTreeList);

/**
 * @brief Menghapus semua komentar yang terkait dengan postID tertentu
 */
void deleteCommentsByPostId(char *postID, List *commentTreeList);

/**
 * @brief Menghapus komentar (atau menolak jika post/comment tidak valid)
 */
void deleteCommentReply(char *postID, int commentID, User creatorCredential, List *commentTreeList, PostList postList);

/**
 * @brief Menambahkan sebuah comment terhadap suatu post (jika commentID = -1) ATAU menambahkan sebuah reply terhadap suatu komentar (jika commentID != -1 dan komentar ada).
 * @param postID
 * @param commentID
 * @param creatorCredential
 * @param commentList
 * @param postList
 */
void addCommentReply(char *postID, int commentID, User creatorCredential, List *commentTreeList, PostList postList);

void handleComment();
void handleDeleteComment();
#endif