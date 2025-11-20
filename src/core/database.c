#include "header/core/database.h"
#include "header/adt/adt-list-linier/list-linier.h"
#include "header/adt/adt-sederhana/adt-sederhana.h"
#include "header/adt/adt-sederhana/user.h"
#include "header/adt/adt-sederhana/datetime.h"

UserList DB_USERS;
IsLoggedUser DB_SESSION;
int GLOBAL_USER_ID_COUNTER = 1;

void init_database() {
    CreateList(&DB_USERS.userList);
    DB_SESSION.isLoggedIn = 0;
    if (GLOBAL_USER_ID_COUNTER < 1) {
        GLOBAL_USER_ID_COUNTER = 1;
    }
}
