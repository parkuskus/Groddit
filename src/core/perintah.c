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

        // F03 - Pengguna
        if (myStrCmp(cmd, "REGISTER") == 0)
        {
            handleRegister();
        }
        else if (myStrCmp(cmd, "LOGIN") == 0)
        {
            handleLogin();
        }
        else if (myStrCmp(cmd, "LOGOUT") == 0)
        {
            handleLogout();
        }
        else if (myStrCmp(cmd, "QUIT") == 0)
        {
            handleQuit();
        }
        // F04 - Profil
        else if (myStrCmp(cmd, "PROFILE") == 0)
        {
            handleProfil();
        }
        // F05 - Subgroddit
        else if (myStrCmp(cmd, "CREATE_SUBGRODDIT") == 0)
        {
            handleCreateSubgroddit();
        }
        else if (myStrCmp(cmd, "VIEW_SUBGRODDIT") == 0)
        {
            handleViewSubgroddits();
        }
        // F06 - Post
        else if (myStrCmp(cmd, "POST") == 0)
        {
            handleCreatePost();
        }
        else if (myStrCmp(cmd, "DELETE_POST") == 0)
        {
            handleDeletePost();
        }
        else if (myStrCmp(cmd, "VIEW_POST") == 0)
        {
            handleViewPosts();
        }
        // F07 - Comment & Reply
        else if (myStrCmp(cmd, "COMMENT") == 0)
        {
            handleComment();
        }
        else if (myStrCmp(cmd, "DELETE_COMMENT") == 0)
        {
            handleDeleteComment();
        }
        // F08 - Voting
        else if (myStrCmp(cmd, "UPVOTE_POST") == 0)
        {
            handleUpvotePost();
        }
        else if (myStrCmp(cmd, "DOWNVOTE_POST") == 0)
        {
            handleDownvotePost();
        }
        else if (myStrCmp(cmd, "UNDO_VOTE_POST") == 0)
        {
            handleUnvotePost();
        }
        else if (myStrCmp(cmd, "UPVOTE_COMMENT") == 0)
        {
            handleUpvoteComment();
        }
        else if (myStrCmp(cmd, "DOWNVOTE_COMMENT") == 0)
        {
            handleDownvoteComment();
        }
        else if (myStrCmp(cmd, "UNDO_VOTE_COMMENT") == 0)
        {
            handleUnvoteComment();
        }
        // F09 - Social
        else if (myStrCmp(cmd, "FOLLOW") == 0)
        {
            handleFollow();
        }
        else if (myStrCmp(cmd, "UNFOLLOW") == 0)
        {
            handleUnfollow();
        }
        else if (myStrCmp(cmd, "FOLLOWERS") == 0)
        {
            handleFollowers();
        }
        else if (myStrCmp(cmd, "FOLLOWING") == 0)
        {
            handleFollowing();
        }
        // F10 - Save & Load
        else if (myStrCmp(cmd, "SAVE") == 0)
        {
            handleSave();
        }
        else if (myStrCmp(cmd, "LOAD") == 0)
        {
            handleLoad();
        }
        else
        {
            printf("Perintah '%s' tidak dikenali!\n", cmd);
        }
    }
}
