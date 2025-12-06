#ifndef USER_H
#define USER_H

#include "datetime.h"
#include "boolean.h"
#include "utils/string/stringOperation.h"

typedef struct User
{
    char *userId;
    char *username;
    char *password;
    int karma;
    DateTime createdAt;
} User;

typedef struct IsLoggedUser
{
    boolean isLoggedIn;
    User LoggedUser;
} IsLoggedUser;

//=== KONSTRUKTOR ===
/**
 * Konstruktor akan digunakan pada registrasi dan load data.
 * @param userId urutan registrasi dari user dengan prefix "USER"
 * @param username
 * @param password
 * @param karma
 * @param createdAt
 */
User makeuser(char *userId, char *username, char *password, int karma, DateTime createdAt);

//=== GETTER ===
/**
 * @brief Mengambil elemen userId dari tipe bentukan User
 * @param user
 */
char *getUserUserId(User user);

/**
 * @brief Mengambil elemen username dari tipe bentukan User
 * @param User
 */
char *getUserUsername(User user);

/**
 * @brief Mengambil elemen password dari tipe bentukan User
 * @param User
 */
char *getUserPassword(User user);

/**
 * @brief Mengambil elemen karma dari tipe bentukan User
 * @param User
 */
int getUserKarma(User user);

/**
 * @brief Mengambil elemen createdAt dari tipe bentukan User
 * @param user
 */
DateTime getUserCreatedAt(User user);

//=== SETTER ===
/*Setter pada user hanya meliputi username, password, dan karma*/
/**
 * @brief Menetapkan elemen username pada tipe bentukan user
 * @param user
 * @param newUsername
 */
void setUserUsername(User *user, char *newUsername);

/**
 * @brief Menetapkan elemen password pada tipe bentukan user
 * @param user
 * @param newPassword
 */
void setUserPassword(User *user, char *newPassword);

/**
 * @brief Menetapkan elemen karma pada tipe bentukan user
 * @param user
 * @param newKarma
 */
void setUserKarma(User *user, int newKarma);

//=== OPERATION ===
/**
 * @brief Menampilkan setiap elemen tipe bentukan
 * @param user
 */
void displayUser(User user);

/**
 * @brief Memebebaskan memori user pada saat user dihapus
 * @param user
 */
void freeUser(User user);
void displayUserWithoutPassword(User user);
#endif