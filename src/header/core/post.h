#ifndef FITURPOST_H
#define FITURPOST_H

#include "adt/adt-list-linier/list-linier.h"
#include "adt/adt-tree/adt-tree.h"
#include "core/subgroddit.h"
#include "utils/mesin/mesinkata.h"
#include "utils/stringutils.h"
#include "utils/wordutils.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LENGTH_CONTENT 500
#define MAX_LENGTH_TITLE 255

extern char *stringInput;
extern FILE *fileInput;
extern SubgrodditList subgrodditList;

void initPostList(PostList *pl);
void freePostList(PostList *pl);

// Masukin ini ke utils mungkin
int scanConsole(char *content, int maxLength, int *out);
int scanConsoleLower(char *content, int maxLength, int *out);
int findPostById(PostList *s, char *id);
int findPostBySubgrodditId(PostList *s, char *subgrodditId);
Post *getPostAt(List l, int idx);
void createPost(SubgrodditList *s, PostList *pl);

// TextUI
void printSeparator();

void viewPost(SubgrodditList *sl, PostList *pl, UserList *ul, List commentTreeList, char *postid);

// ===== FUNGSI INI MASIH BELUM BISA DIPAKAI =====
void deletePost(PostList *pl, char *currentUserId, List *commentTreeList);
void deletePostById(PostList *pl, char *postId, char *currentUserId, List *commentTreeList, boolean skipConfirmation);

// Handler functions for command dispatcher
void handleCreatePost();
void handleDeletePost();
void handleViewPosts();

#endif