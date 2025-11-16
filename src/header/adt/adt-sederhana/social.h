#ifndef SOCIAL_H
#define SOCIAL_H

#include "../adt-list-linier/list-linier.h"

typedef struct Social
{
    char *follower_id;
    char *following_id;
} Social;

typedef struct SocialList
{
    List social_list;
} SocialList;

//=== KONSTRUKTOR ===
/**
 * @brief Membuat tipe data social
 * @param follower_id
 * @param following_id
 */
Social makeSocial(
    char *follower_id,
    char *following_id);


//=== GETTER ===
/**
 * @brief Mengambil elemen following_id dari tipe bentukan social
 * @param social
 */
char* getSocialFollowingId(Social social);

/**
 * @brief Mengambil elemen follower_id dari tipe bentukan social
 * @param social
 */
char* getSocialFollowerId(Social social);

//=== SETTER ===
/*Pada Social operasi yang dibuat meliputi pembuatan dan penghapusan, terutama karena operasi yang
  diterapkan pada social melibatkan tree, jadi setter tidak begitu dibutuhkan pada tipe bentukan ini*/

//=== OPERATION ===
/**
 * @brief Menampilkan setiap elemen tipe bentukan
 * @param social
 */
void displaySocial (Social social);

/**
 * @brief Memebebaskan memori social pada saat social dihapus
 * @param social
 */
void freeSocial (Social social);


#endif