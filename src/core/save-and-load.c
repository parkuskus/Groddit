#include "core/save-and-load.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <errno.h>

void load (
    char *folderName, 
    List *listOfComment, 
    List *listOfPost, 
    List *listOfSocial,
    List *listOfSubgroddit,
    List *listOfUser,
    List *listofVote
){
    char *commentDir = "/comment.csv";
    char *postDir = "/post.csv";
    char *socialDir = "/social.csv";
    char *subgrodditDir = "/subgroddit.csv";
    char *userDir = "/user.csv";
    char *voteDir = "/voting.csv";
    char path[256];

    struct stat buff;
    int signal = stat(folderName, &buff);
    if (signal + 1){
        FILE *commentConf;
        FILE *postConf;
        FILE *socialConf;
        FILE *subgrodditConf;
        FILE *userConf;
        FILE *voteConf;
        
        strConcat(folderName, commentDir, path);
        commentConf    = fopen(path, "r");
        
        strConcat(folderName, postDir, path);
        postConf       = fopen(path, "r");
        
        strConcat(folderName, socialDir, path);
        socialConf     = fopen(path, "r");
        
        strConcat(folderName, subgrodditDir, path);
        subgrodditConf = fopen(path, "r");
        
        strConcat(folderName, userDir, path);
        userConf       = fopen(path, "r");
        
        strConcat(folderName, voteDir, path);
        voteConf       = fopen(path, "r");
        
        if (commentConf     == NULL || 
            postConf        == NULL ||
            socialConf      == NULL ||
            subgrodditConf  == NULL ||
            userConf        == NULL ||
            voteConf        == NULL){
            printf("File gagal dimuat.");
            return;
        }

        // STARTWORD(FILE_INPUT, NULL,commentConf);
        //pengolahan list untuk comment;

        STARTWORD(FILE_INPUT, NULL, postConf);
        char post_id[256],subgroddit_id[256],author_id[256],title[256],content[256];
        int year, month, date, hour, minutes, second;
        DateTime created_at;
        int upvotes,downvotes, accUpV, accDownV;
        ElType loadPost;
        loadPost.data_type = ENUM_TYPE_POST;
        if (currentWord.TabWord[0] == 'p'){
            for (int i = 0; i < 8; i++) ADVWORD();
        }
        while (!EndWord){
            str_copy(post_id, currentWord.TabWord);
            ADVWORD();
            str_copy(subgroddit_id,currentWord.TabWord);
            ADVWORD();
            str_copy(author_id,currentWord.TabWord);
            ADVWORD();
            str_copy(title,currentWord.TabWord);
            ADVWORD();
            str_copy(content,currentWord.TabWord);
            ADVWORD();
            sscanf(currentWord.TabWord,"%d-%d-%d %d:%d:%d", &year, &month, &date, &hour, &minutes, &second);
            created_at = makeTime(date, month, year, hour, minutes, second);
            ADVWORD();
            upvotes = atoi(currentWord.TabWord);
            ADVWORD();
            downvotes = atoi(currentWord.TabWord);
            ADVWORD();

            loadPost.Element.post = makePost(post_id, subgroddit_id, author_id, title, content, created_at, upvotes, downvotes);
            insertLast(listOfPost, loadPost);
        }
    }else{
        printf("error: %s\n", strerror(errno));
    }

    // STARTWORD(FILE_INPUT, NULL, socialConf);
    //Pengolahan list untuk social;


    // STARTWORD(FILE_INPUT, NULL, subgrodditConf);
    //Pengolahan list untuk subgroddit


    // STARTWORD(FILE_INPUT, NULL, userConf);
    //Pengolahan list untuk user


    // STARTWORD(FILE_INPUT, NULL, voteConf);
    //Pengolahan list untuk vote

}

void save (
    char *folderName, 
    List listOfComment, 
    List listOfPost, 
    List listOfSocial,
    List listOfSubgroddit,
    List listOfUser,
    List listofVote
);


