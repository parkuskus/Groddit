#ifndef USER_H
#define USER_H

typedef struct User {
    int user_id;
    char* username;
    char* password;
    int karma; 
    // time_t created_at;


}User;

#endif