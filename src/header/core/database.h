#ifndef DATABASE_H
#define DATABASE_H

#include "header/adt/adt-list-linier/list-linier.h"
#include "header/adt/adt-sederhana/adt-sederhana.h"
#include "header/adt/adt-sederhana/user.h"
#include "header/adt/adt-sederhana/post.h"
#include "header/adt/adt-sederhana/comment.h"
#include "header/adt/adt-sederhana/social.h"
#include "header/adt/adt-sederhana/vote.h"

extern UserList DB_USERS;
extern IsLoggedUser DB_SESSION;
extern int GLOBAL_USER_ID_COUNTER;

typedef struct {
    List postList;    
} PostDB;

extern PostDB DB_POSTS;

typedef struct {
    List commentList; 
} CommentDB;

extern CommentDB DB_COMMENTS;

typedef struct {
    List socialList;  
} SocialDB;

extern SocialDB DB_SOCIAL;

typedef struct {
    List voteList;    
} VoteDB;

extern VoteDB DB_VOTES;

void init_database();

#endif
