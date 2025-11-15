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

#endif