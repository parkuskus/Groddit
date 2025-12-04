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
#include "header/core/voting.h"

static void clearScreen(void)
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

static void printHelp()
{
    printf("Daftar perintah yang tersedia:\n");
    printf(" - REGISTER\n");
    printf(" - LOGIN\n");
    printf(" - LOGOUT\n");
    printf(" - QUIT\n");
    printf(" - PROFIL <username>\n");
    printf(" - CREATE_SUBGRODDIT <name>\n");
    printf(" - VIEW_SUBGRODDITS\n");
    printf(" - POST <subgroddit> <title> <body>\n");
    printf(" - DELETE_POST <post_id>\n");
    printf(" - VIEW_POSTS <subgroddit>\n");
    printf(" - COMMENT <post_id> <comment_id>    (use -1 for top-level comment)\n");
    printf(" - DELETE_COMMENT <post_id> <comment_id>\n");
    printf(" - UPVOTE_POST <post_id>\n");
    printf(" - DOWNVOTE_POST <post_id>\n");
    printf(" - UNDO_VOTE_POST <post_id>\n");
    printf(" - FOLLOW <target> OR FOLLOW <userA> <userB>\n");
    printf(" - UNFOLLOW <target> OR UNFOLLOW <userA> <userB>\n");
    printf(" - FOLLOWERS <user>\n");
    printf(" - FOLLOWING <user>\n");
}

void main_loop()
{
    init_database();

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
        else if (myStrCmp(cmd, "HELP") == 0)
        {
            printHelp();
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
        else if (myStrCmp(cmd, "PROFIL") == 0)
        {
            handleProfil();
        }
        // F05 - Subgroddit
        else if (myStrCmp(cmd, "CREATE_SUBGRODDIT") == 0)
        {
            handleCreateSubgroddit();
        }
        else if (myStrCmp(cmd, "VIEW_SUBGRODDITS") == 0)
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
        else if (myStrCmp(cmd, "VIEW_POSTS") == 0)
        {
            handleViewPosts();
        }
        // F07 - COMMENT & REPLY
        else if (myStrCmp(cmd, "COMMENT") == 0)
        {
            handleComment();
        }
        else if (myStrCmp(cmd, "DELETE_COMMENT") == 0)
        {
            handleDeleteComment();
        }
        // F08 - Vote
        else if (myStrCmp(cmd, "UPVOTE_POST") == 0)
        {
            handleUpvote();
        }
        else if (myStrCmp(cmd, "DOWNVOTE_POST") == 0)
        {
            handleDownvote();
        }
        else if (myStrCmp(cmd, "UNDO_VOTE_POST") == 0)
        {
            handleUnvote();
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
        else
        {
            printf("Perintah '%s' tidak dikenali!\n", cmd);
        }
    }
}
