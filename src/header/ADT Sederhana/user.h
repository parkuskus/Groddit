#ifndef USER_H
#define USER_H

#include "datetime.h"
#include "../boolean.h"

typedef struct User {
    int user_id;
    char* username;
    char* password;
    int karma; 
    DateTime created_at;
}User;

typedef struct isLoggedUser {
    boolean isLogged;
    User LoggedUser;
}isLoggedUser;

#endif