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
 *
 * NOTE: implementation now returns a globally-unique ID across the entire
 * comment database (scans all trees). The `postId` parameter is accepted for
 * API compatibility but is ignored by the generator to prevent duplicate IDs
 * between posts.
 *
 * @param commentTreeList pointer to list-of-tree containing comment data
 * @param postId optional post id (ignored by current implementation)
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
 *
 * NOTE: the deletion is parent-aware: if a comment is found as a root of a
 * tree then the whole tree is removed. Otherwise, the function finds the
 * parent of the target comment and removes only the target subtree (cascade
 * delete), preserving other independent top-level comments.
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