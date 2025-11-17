#ifndef VOTE_H
#define VOTE_H

#include "../adt-list-linier/list-linier.h"
#include "../../utils/string/stringOperation.h"

typedef struct Vote
{
    char *userId;
    char *targetType;
    char *targetId;
    char *voteType;
} Vote;

typedef struct VoteList
{
    List vote_list;
} VoteList;

//=== KONSTRUKTOR ===
/**
 * @brief Menghasilkan tipe bentukan vote
 * @param userId
 * @param targetType POST atau COMMENT
 * @param targetId ID dari post atau comment
 * @param voteType UPVOTE atau DOWNVOTE
 */
Vote makeVote(char *userId, char *targetType, char *targetId, char *voteType);

//=== GETTER ===
/**
 * @brief Mengambil elemen userId dari tipe bentukan vote
 * @param vote
 */
char* getVoteUserId(Vote vote);

/**
 * @brief Mengambil elemen targetType dari tipe bentukan vote
 * @param vote
 */
char* getVoteTargetType(Vote vote);

/**
 * @brief Mengambil elemen targetId dari tipe bentukan vote
 * @param vote
 */
char* getVoteTargetId(Vote vote);

/**
 * @brief Mengambil elemen voteType dari tipe bentukan vote
 * @param vote
 */
char* getVoteType(Vote vote);

//=== SETTER ===
/*Setter pada user hanya meliputi voteType*/
/**
 * @brief Menetapkan elemen voteType pada tipe bentukan vote
 * @param user
 * @param newUsername
 */
void setVoteType(Vote* vote, char* voteType);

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