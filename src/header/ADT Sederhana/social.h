#ifndef SOCIAL_H
#define SOCIAL_H

typedef struct Social{
    char* follower_id;
    char* following_id;
}Social;

//=== KONSTRUKTOR ===
/**
 * @brief Membuat tipe data social
 * @param follower_id
 * @param following_id
 */
Social makeSocial(
    char* follower_id,
    char* following_id
);

#endif