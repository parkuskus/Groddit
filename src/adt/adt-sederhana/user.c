#include "adt/adt-sederhana/user.h"
#include <stdlib.h>
#include <stdio.h>

//=== KONSTRUKTOR ===
User makeuser(char *userId, char *username, char *password, int karma, DateTime createdAt)
{
    User u;
    int len;

    // userId
    len = str_length(userId);
    u.userId = malloc(len + 1);
    str_copy(u.userId, userId);

    // username
    len = str_length(username);
    u.username = malloc(len + 1);
    str_copy(u.username, username);

    // password
    len = str_length(password);
    u.password = malloc(len + 1);
    str_copy(u.password, password);

    // others
    u.karma = karma;
    u.createdAt = createdAt;

    return u;
}

//=== GETTER ===
char *getUserUserId(User user)
{
    return user.userId;
}

char *getUserUsername(User user)
{
    return user.username;
}

char *getUserPassword(User user)
{
    return user.password;
}

int getUserKarma(User user)
{
    return user.karma;
}

DateTime getUserCreatedAt(User user)
{
    return user.createdAt;
}

//=== SETTER ===
void setUserUsername(User *user, char *newUsername)
{
    int len = str_length(newUsername);

    free(user->username);

    user->username = malloc(len + 1);
    str_copy(user->username, newUsername);
}

void setUserPassword(User *user, char *newPassword)
{
    int len = str_length(newPassword);

    free(user->password);

    user->password = malloc(len + 1);
    str_copy(user->password, newPassword);
}

void setUserKarma(User *user, int newKarma)
{
    user->karma = newKarma;
}

//=== OPERATION ===
void displayUser(User user)
{
    printf("User ID        : %s\n", user.userId);
    printf("Username       : %s\n", user.username);
    printf("Password       : %s\n", user.password);
    printf("Karma          : %d\n", user.karma);

    printf("Created At ");
    displayDateTime(user.createdAt);
}

void displayUserWithoutPassword(User user)
{
    printf("User ID        : %s\n", user.userId);
    printf("Username       : %s\n", user.username);
    printf("Karma          : %d\n", user.karma);

    printf("Created At ");
    displayDateTime(user.createdAt);
}

void freeUser(User user)
{
    free(user.userId);
    free(user.username);
    free(user.password);
}
