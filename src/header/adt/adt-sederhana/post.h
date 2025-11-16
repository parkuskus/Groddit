#ifndef POST_H
#define POST_H

#include "datetime.h"
#include "../adt-list-linier/list-linier.h"

typedef struct Post
{
    char *post_id;
    char *subgroddit_id;
    char *author_id;
    char *title;
    char *content;
    DateTime created_at;
    int upvotes;
    int downvotes;
} Post;

/**
 * Post List menjadi tipe data bentukan yang
 * menyimpan daftar post selama program berjalan.
 */
typedef struct PostList
{
    List post_list;
} PostList;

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
Post makePost(
    char *post_id,
    char *subgroddit_id,
    char *author_id,
    char *title,
    char *content,
    DateTime created_at,
    int upvotes,
    int downvotes);

//=== GETTER ===
/**
 * @brief Mengambil elemen post_id dari tipe bentukan Post
 * @param post
 */
char* getPostId(Post post);

/**
 * @brief Mengambil elemen subgroddit_id dari tipe bentukan Post
 * @param post
 */
char* getPostSubgrodditId(Post post);

/**
 * @brief Mengambil elemen author_id dari tipe bentukan Post
 * @param post
 */
char* getPostAuthorId(Post post);

/**
 * @brief Mengambil elemen title dari tipe bentukan Post
 * @param post
 */
char* getPostTitle(Post post);

/**
 * @brief Mengambil elemen content dari tipe bentukan Post
 * @param post
 */
char* getPostContent(Post post);

/**
 * @brief Mengambil elemen created_at dari tipe bentukan Post
 * @param post
 */
DateTime getPostCreatedAt(Post post);

/**
 * @brief Mengambil elemen upvote dari tipe bentukan Post
 * @param post
 */
int getPostUpvote(Post post);

/**
 * @brief Mengambil elemen downvote dari tipe bentukan Post
 * @param post
 */
int getPostDownvote(Post post);

//=== SETTER ===
/*Karena operasi yang dilakukan pada post hanya mencakup pada melihat, membuat, dan menghapus
  (tidak termasuk mengedit), maka tidak ada setter pada tipe bentukan ini*/

//=== OPERATION ===
/**
 * @brief Menampilkan setiap elemen tipe bentukan
 * @param post
 */
void displayPost (Post post);

/**
 * @brief Memebebaskan memori post pada saat post dihapus
 * @param post
 */
void freePost (Post post);

#endif