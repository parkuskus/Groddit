#ifndef USER_H
#define USER_H

#include "datetime.h"
#include "../../boolean.h"
#include "../ADT List Linier/listlinier.h"

typedef struct User {
    char* user_id;
    char* username;
    char* password;
    int karma; 
    DateTime created_at;
}User;

typedef struct IsLoggedUser {
    boolean isLoggedIn;
    User LoggedUser;
}isLoggedUser;

typedef struct UserList {
    List user_list;
}UserList;

//=== KONSTRUKTOR ===
/**
 * Konstruktor akan digunakan pada registrasi dan load data.
 * @param user_id urutan registrasi dari user dengan prefix "USER"
 * @param username 
 * @param password
 * @param karma
 * @param created_at
 */
User makeuser (char* user_id, char* username, char* password, int karma, DateTime created_at);


#endif