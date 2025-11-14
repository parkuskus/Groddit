#ifndef VOTE_H
#define VOTE_H

typedef struct User {
    int user_id;
    char* target_type;
    int target_id;
    char* vote_type;
}User;

#endif