#include <stdio.h>
#include <stdlib.h>

#include "header/core/database.h"
#include "header/core/voting.h"
#include "header/adt/adt-sederhana/user.h"
#include "header/adt/adt-sederhana/post.h"
#include "header/adt/adt-sederhana/comment.h"
#include "header/adt/adt-list-linier/list-linier.h"
#include "header/utils/stringutils.h"
#include "header/utils/wordutils.h"
#include "header/utils/mesin/mesinkata.h"
#include "header/adt/adt-sederhana/datetime.h"


void addDummyUser(char *id, char *username) {
    User u = makeuser(id, username, "password123", 0, getTimeNow());

    ElType e;
    e.data_type = ENUM_TYPE_USER;
    e.Element.user = u;

    insertLast(&DB_USERS.userList, e);
}

void addDummyPost(char *postId, char *authorId) {
    Post p = makePost(
        postId,
        "SUBG001",
        authorId,
        "Judul Dummy",
        "Isi post dummy",
        getTimeNow(),
        0,
        0
    );

    ElType e;
    e.data_type = ENUM_TYPE_POST;
    e.Element.post = p;

    insertLast(&DB_POSTS.postList, e);
}

void addDummyComment(int commentId, char *authorId, char *parentPostId) {
    Comment c = makeComment(
        commentId,
        parentPostId,    
        authorId,        
        -1,              
        "isi komentar dummy",
        0,               
        0                
    );

    ElType e;
    e.data_type = ENUM_TYPE_COMMENT;
    e.Element.comment = c;

    insertLast(&DB_COMMENTS.commentList, e);
}



int main() {
    printf("DRIVER VOTING\n");

    init_database();

    addDummyUser("USER001", "kalyca");
    addDummyUser("USER002", "aufar");

    DB_SESSION.isLoggedIn = 1;
    DB_SESSION.LoggedUser = makeuser("USER001", "kalyca", "password123", 0, getTimeNow());

    addDummyPost("POST001", "USER002");
    addDummyComment(1, "USER002", "POST001");

    printf("\nDummy data siap!\n");
    printf("USER001 akan melakukan voting pada POST001 dan komentar 1.\n\n");

    printf("Test Upvote POST001\n");
    {
        char input[] = "POST001";
        STARTWORD(STRING_INPUT, input, NULL);
        handleUpvote();

        Address p = DB_POSTS.postList;
        printf("Post upvotes: %d\n", INFO(p).Element.post.upvotes);

        Address user2 = DB_USERS.userList->next;
        printf("USER002 karma: %d\n\n", INFO(user2).Element.user.karma);
    }

    printf("Test Downvote Comment 1\n");
    {
        char input[] = "1";
        STARTWORD(STRING_INPUT, input, NULL);
        handleDownvote();

        Address c = DB_COMMENTS.commentList;
        printf("Comment downvotes: %d\n", INFO(c).Element.comment.downvotes);

        Address user2 = DB_USERS.userList->next;
        printf("USER002 karma: %d\n\n", INFO(user2).Element.user.karma);
    }

    printf("Test Unvote POST001\n");
    {
        char input[] = "POST001";
        STARTWORD(STRING_INPUT, input, NULL);
        handleUnvote();

        Address p = DB_POSTS.postList;
        printf("Post upvotes (after unvote): %d\n", INFO(p).Element.post.upvotes);

        Address user2 = DB_USERS.userList->next;
        printf("USER002 karma: %d\n\n", INFO(user2).Element.user.karma);
    }

    printf("DRIVER SELESAI \n");
    return 0;
}
