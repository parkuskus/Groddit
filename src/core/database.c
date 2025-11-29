#include <stdio.h>
#include <stdlib.h>

#include "header/core/database.h"

UserList DB_USERS;
IsLoggedUser DB_SESSION;
int GLOBAL_USER_ID_COUNTER = 1;

PostDB DB_POSTS;
CommentDB DB_COMMENTS;
SocialDB DB_SOCIAL;
VoteDB DB_VOTES;


void init_database() {
    CreateList(&DB_USERS.userList);

    DB_SESSION.isLoggedIn = 0;
    if (GLOBAL_USER_ID_COUNTER < 1) {
        GLOBAL_USER_ID_COUNTER = 1;
    }

    CreateList(&DB_POSTS.postList);

    CreateList(&DB_COMMENTS.commentList);

    CreateList(&DB_SOCIAL.socialList);

    CreateList(&DB_VOTES.voteList);

    printf("Database initialized successfully.\n");
}
