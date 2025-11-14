#ifndef USER_H
#define USER_H

#include "datetime.h"

typedef struct User {
    int user_id;
    char* username;
    char* password;
    int karma; 
    DateTime created_at;


}User;

#endif