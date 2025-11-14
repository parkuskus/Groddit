#ifndef USER_H
#define USER_H

typedef struct Social{
    int follower_id;
    int following_id;
}Social;

//=== KONSTRUKTOR ===
/**
 * @brief Membuat tipe data social
 * @param follower_id
 * @param following_id
 */
Social makeSocial(
    int follower_id,
    int following_id
);

#endif