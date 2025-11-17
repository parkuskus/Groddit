#ifndef POST_H
#define POST_H

#include "datetime.h"
#include "../adt-list-linier/list-linier.h"
#include "../../utils/string/stringOperation.h"

typedef struct Post
{
    char *postId;
    char *subgrodditId;
    char *authorId;
    char *title;
    char *content;
    DateTime createdAt;
    int upvotes;
    int downvotes;
} Post;

/**
 * Post List menjadi tipe data bentukan yang
 * menyimpan daftar post selama program berjalan.
 */
typedef struct PostList
{
    List postList;
} PostList;

//=== KONSTRUKTOR ===
/**
 * @brief Membuat tipe data post
 * @param postId id dari post merupakan increment dari post sebelumnya
 * @param subgrodditId
 * @param authorId
 * @param title
 * @param content
 * @param createdAt
 * @param upvotes
 * @param downvotes
 */
Post makePost(
    char *postId,
    char *subgrodditId,
    char *authorId,
    char *title,
    char *content,
    DateTime createdAt,
    int upvotes,
    int downvotes);

//=== GETTER ===
/**
 * @brief Mengambil elemen postId dari tipe bentukan Post
 * @param post
 */
char* getPostId(Post post);

/**
 * @brief Mengambil elemen subgrodditId dari tipe bentukan Post
 * @param post
 */
char* getPostSubgrodditId(Post post);

/**
 * @brief Mengambil elemen authorId dari tipe bentukan Post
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
 * @brief Mengambil elemen createdAt dari tipe bentukan Post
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