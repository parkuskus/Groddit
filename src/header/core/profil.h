#ifndef PROFIL_H
#define PROFIL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "adt/adt-sederhana/adt-sederhana.h"
#include "adt/adt-list-linier/list-linier.h"
#include "adt/adt-graph/adt-graph.h"
#include "adt/adt-tree/adt-tree.h"
#include "adt/adt-sederhana/datetime.h"

/* Mengecek apakah username ada dalam UserList */
boolean isUserExistInList(UserList l, char *usernameSearch);

/* Menyalin profil user (struct User) berdasarkan username */
void copyProfil(UserList l, char *usernameSearch, User *user);

/* Mencari username berdasarkan userId */
char* getUsernameById(UserList l, char *userId);

/* Mencari user node berdasarkan userId dari DB_USERS global */
Address findUserById(char *userId);

/* Menghitung jumlah komentar yang dibuat user tertentu */
int hitungComment(CommentList l, User userSearch);

/* Menghitung jumlah post yang dibuat user tertentu */
int hitungPost(PostList l, User userSearch);

/* Mengambil 3 post terakhir milik user tertentu */
void getLast3PostByUser(PostList l, char *username, Post *a, Post *b, Post *c);

/* Mencari Subgroddit berdasarkan subgrodditId */
void findSubgroddit(SubgrodditList l, char *subgrodditId, Subgroddit *result);

/* Menampilkan tampilan profil untuk pengguna */
void profil(
    char *userRequest,
    boolean login,
    User accessUser,
    UserList l,
    CommentList c,
    PostList p,
    Graph G,
    UserMapping map,
    SubgrodditList sl);

/* Handler to be called from command dispatcher. Reads username from input and
    invokes `profil` using globals from the database. */
void handleProfil();

/* Helper: traverse comment Tree and append copies into CommentList out */
void traverseAndAppendComments(Tree *T, CommentList *out);

#endif
