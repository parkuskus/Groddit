#ifndef DATABASE_H
#define DATABASE_H

#include "adt/adt-list-linier/list-linier.h"
#include "adt/adt-sederhana/adt-sederhana.h"
#include "adt/adt-sederhana/user.h"

extern UserList DB_USERS;         
extern IsLoggedUser DB_SESSION;   
extern int GLOBAL_USER_ID_COUNTER;

void init_database();

#endif
