#ifndef DATABASE_H
#define DATABASE_H

#include "header/adt/adt-list-linier/list-linier.h"
#include "header/adt/adt-tree/adt-tree.h"
#include "header/adt/adt-sederhana/user.h"
#include "header/adt/adt-sederhana/post.h"
#include "header/adt/adt-graph/adt-graph.h"
#include "header/adt/adt-sederhana/vote.h"
#include "header/adt/adt-sederhana/subgroddit.h"

extern UserList DB_USERS;
extern IsLoggedUser DB_SESSION;
extern int GLOBAL_USER_ID_COUNTER;

typedef struct
{
    List postList;
} PostDB;
extern PostDB DB_POSTS;

typedef struct
{
    List subgrodditList;
} SubgrodditDB;
extern SubgrodditDB DB_SUBGRODDIT;

typedef struct
{
    Tree *commentTree;
} CommentDB;
extern CommentDB DB_COMMENTS;

typedef struct
{
    Graph socialGraph;
} SocialDB;
extern SocialDB DB_SOCIAL;

typedef struct
{
    List voteList;
} VoteDB;
extern VoteDB DB_VOTES;

void init_database();

#endif
