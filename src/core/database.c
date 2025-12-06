
#include <stdio.h>
#include <stdlib.h>
#include "core/database.h"
#include "core/save-and-load.h"

UserList DB_USERS;
IsLoggedUser DB_SESSION;
int GLOBAL_USER_ID_COUNTER = 1;

PostDB DB_POSTS;
CommentDB DB_COMMENTS;
SocialDB DB_SOCIAL;
VoteDB DB_VOTES;
SubgrodditDB DB_SUBGRODDIT;

void init_database()
{

    CreateList(&DB_USERS.userList);
    DB_SESSION.isLoggedIn = 0;

    if (GLOBAL_USER_ID_COUNTER < 1)
    {
        GLOBAL_USER_ID_COUNTER = 1;
    }

    CreateList(&DB_POSTS.postList);

    CreateList(&DB_COMMENTS.commentTreeList);

    DB_SOCIAL.socialGraph = createGraph(0);

    CreateList(&DB_SUBGRODDIT.subgrodditList);

    CreateList(&DB_VOTES.voteList);
    handleLoad();

    printf("Database initialized successfully.\n");
}
