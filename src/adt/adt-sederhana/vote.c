#include "../../header/adt/adt-sederhana/vote.h"

typedef struct Vote {
    char* user_id;
    char* target_type;
    char target_id;
    char* vote_type;
}Vote;


//=== KONSTRUKTOR ===
/**
 * @brief Menghasilkan tipe bentukan vote
 * @param user_id 
 * @param target_type POST atau COMMENT
 * @param target_id ID dari post atau comment
 * @param vote_type
 */
Vote makeVote(char* user_id, char* target_type, char* target_id, char* vote_type);
