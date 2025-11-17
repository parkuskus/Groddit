#ifndef SOCIAL_H
#define SOCIAL_H

#include "../adt-list-linier/list-linier.h"
#include "../../utils/string/stringOperation.h"

typedef struct Social
{
    char *followerId;
    char *followingId;
} Social;

typedef struct SocialList
{
    List socialList;
} SocialList;

//=== KONSTRUKTOR ===
/**
 * @brief Membuat tipe data social
 * @param follwerId
 * @param followingId
 */
Social makeSocial(
    char *followerId,
    char *followingId);


//=== GETTER ===
/**
 * @brief Mengambil elemen followingId dari tipe bentukan social
 * @param social
 */
char* getSocialFollowingId(Social social);

/**
 * @brief Mengambil elemen follwerId dari tipe bentukan social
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