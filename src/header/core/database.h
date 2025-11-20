#ifndef DATABASE_H
#define DATABASE_H

#include "header/adt/adt-list-linier/list-linier.h"
#include "header/adt/adt-sederhana/adt-sederhana.h"
#include "header/adt/adt-sederhana/user.h"

extern UserList DB_USERS;         
extern IsLoggedUser DB_SESSION;   
extern int GLOBAL_USER_ID_COUNTER;

void init_database();

#endif
