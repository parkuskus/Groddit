#ifndef VOTE_H
#define VOTE_H

#include "../adt-list-linier/list-linier.h"

typedef struct Vote
{
    char *user_id;
    char *target_type;
    char target_id;
    char *vote_type;
} Vote;

typedef struct VoteList
{
    List vote_list;
} VoteList;

//=== KONSTRUKTOR ===
/**
 * @brief Menghasilkan tipe bentukan vote
 * @param user_id
 * @param target_type POST atau COMMENT
 * @param target_id ID dari post atau comment
 * @param vote_type UPVOTE atau DOWNVOTE
 */
Vote makeVote(char *user_id, char *target_type, char *target_id, char *vote_type);

//=== GETTER ===
/**
 * @brief Mengambil elemen user_id dari tipe bentukan vote
 * @param vote
 */
char* getVoteUserId(Vote vote);

/**
 * @brief Mengambil elemen target_type dari tipe bentukan vote
 * @param vote
 */
char* getVoteTargetType(Vote vote);

/**
 * @brief Mengambil elemen target_id dari tipe bentukan vote
 * @param vote
 */
char* getVoteTargetId(Vote vote);

/**
 * @brief Mengambil elemen vote_type dari tipe bentukan vote
 * @param vote
 */
char* getVoteType(Vote vote);

//=== SETTER ===
/*Setter pada user hanya meliputi vote_type*/
/**
 * @brief Menetapkan elemen vote_type pada tipe bentukan vote
 * @param user
 * @param newUsername
 */
void setVoteType(Vote* vote, char* vote_type);

//=== OPERATION ===
/**
 * @brief Menampilkan setiap elemen tipe bentukan
 * @param vote
 */
void displayVote (Vote vote);

/**
 * @brief Memebebaskan memori vote pada saat vote dihapus
 * @param vote
 */
void freeVote (Vote vote);


#endif