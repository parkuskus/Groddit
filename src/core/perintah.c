#include <stdio.h>

#include "header/utils/mesin/mesinkata.h"
#include "header/utils/stringutils.h"
#include "header/core/database.h"
#include "header/core/pengguna.h"
#include "header/core/profil.h"
#include "header/core/social.h"
#include "header/core/comment-reply.h"
#include "header/core/subgroddit.h"
#include "header/core/post.h"
#include "header/core/save-and-load.h"
#include "header/core/voting.h"

void main_loop()
{

    while (1)
    {
        printf(">> ");

        STARTWORD(USER_INPUT, NULL, NULL);
        if (EndWord)
        {
            continue;
        }

        char cmd[256];

        int i;
        for (i = 0; i < currentWord.Length && i < 255; i++)
        {
            cmd[i] = currentWord.TabWord[i];
        }
        cmd[i] = '\0';

        toUpperStr(cmd);

        // Menu
        if (myStrCmp(cmd, "MENU") == 0 || myStrCmp(cmd, "HELP") == 0)
        {
            handleMenu();
        }
        // F03 - Pengguna
        else if (myStrCmp(cmd, "REGISTER") == 0)
        {
            handleRegister();
            printf("\n");            
        }
        else if (myStrCmp(cmd, "LOGIN") == 0)
        {
            handleLogin();
            printf("\n");
        }
        else if (myStrCmp(cmd, "LOGOUT") == 0)
        {
            handleLogout();
            printf("\n");
        }
        else if (myStrCmp(cmd, "QUIT") == 0)
        {
            handleQuit();
            printf("\n");
        }
        // F04 - Profil
        else if (myStrCmp(cmd, "PROFILE") == 0)
        {
            handleProfil();
            printf("\n");
        }
        // F05 - Subgroddit
        else if (myStrCmp(cmd, "CREATE_SUBGRODDIT") == 0)
        {
            handleCreateSubgroddit();
            printf("\n");
        }
        else if (myStrCmp(cmd, "VIEW_SUBGRODDIT") == 0)
        {
            handleViewSubgroddits();
            printf("\n");
        }
        // F06 - Post
        else if (myStrCmp(cmd, "POST") == 0)
        {
            handleCreatePost();
            printf("\n");
        }
        else if (myStrCmp(cmd, "DELETE_POST") == 0)
        {
            handleDeletePost();
            printf("\n");
        }
        else if (myStrCmp(cmd, "VIEW_POST") == 0)
        {
            handleViewPosts();
            printf("\n");   
        }
        // F07 - Comment & Reply
        else if (myStrCmp(cmd, "COMMENT") == 0)
        {
            handleComment();
            printf("\n");   
        }
        else if (myStrCmp(cmd, "DELETE_COMMENT") == 0)
        {
            handleDeleteComment();
            printf("\n");   
        }
        // F08 - Voting
        else if (myStrCmp(cmd, "UPVOTE_POST") == 0)
        {
            handleUpvotePost();
            printf("\n");
        }
        else if (myStrCmp(cmd, "DOWNVOTE_POST") == 0)
        {
            handleDownvotePost();
            printf("\n");
        }
        else if (myStrCmp(cmd, "UNDO_VOTE_POST") == 0)
        {
            handleUnvotePost();
            printf("\n");
        }
        else if (myStrCmp(cmd, "UPVOTE_COMMENT") == 0)
        {
            handleUpvoteComment();
            printf("\n");
        }
        else if (myStrCmp(cmd, "FRIEND_RECCOMENDATION")==0)
        {
            handleReccomendation();
            printf("\n");
        }
        else if (myStrCmp(cmd, "DOWNVOTE_COMMENT") == 0)
        {
            handleDownvoteComment();
            printf("\n");
        }
        else if (myStrCmp(cmd, "UNDO_VOTE_COMMENT") == 0)
        {
            handleUnvoteComment();
            printf("\n");
        }
        // F09 - Social
        else if (myStrCmp(cmd, "FOLLOW") == 0)
        {
            handleFollow();
            printf("\n");
        }
        else if (myStrCmp(cmd, "UNFOLLOW") == 0)
        {
            handleUnfollow();
            printf("\n");
        }
        else if (myStrCmp(cmd, "FOLLOWERS") == 0)
        {
            handleFollowers();
            printf("\n");
        }
        else if (myStrCmp(cmd, "FOLLOWING") == 0)
        {
            handleFollowing();
            printf("\n");
        }
        // F10 - Save & Load
        else if (myStrCmp(cmd, "SAVE") == 0)
        {
            handleSave();
            printf("\n");
        }
        else if (myStrCmp(cmd, "LOAD") == 0)
        {
            handleLoad();
            printf("\n");
        }
        else
        {
            printf("Perintah '%s' tidak dikenali!\n", cmd);
            printf("\n");
        }
    }
}
