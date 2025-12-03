#include "adt/adt-sederhana/vote.h"
#include <stdlib.h>
#include <stdio.h>

//=== KONSTRUKTOR ===

Vote makeVote(char *userId, char *targetType, char *targetId, char *voteType)
{
    Vote v;
    int len;

    // userId
    len = str_length(userId);
    v.userId = (char *)malloc((len + 1) * sizeof(char));
    str_copy(v.userId, userId);

    // targetType
    len = str_length(targetType);
    v.targetType = (char *)malloc((len + 1) * sizeof(char));
    str_copy(v.targetType, targetType);

    // targetId  (FIXED: uses char*)
    len = str_length(targetId);
    v.targetId = (char *)malloc((len + 1) * sizeof(char));
    str_copy(v.targetId, targetId);

    // voteType
    len = str_length(voteType);
    v.voteType = (char *)malloc((len + 1) * sizeof(char));
    str_copy(v.voteType, voteType);

    return v;
}

//=== GETTER ===

char *getVoteUserId(Vote vote)
{
    return vote.userId;
}

char *getVoteTargetType(Vote vote)
{
    return vote.targetType;
}

char *getVoteTargetId(Vote vote)
{
    return vote.targetId; // FIXED: returns char*
}

char *getVoteType(Vote vote)
{
    return vote.voteType;
}

//=== SETTER ===

void setVoteType(Vote *vote, char *voteType)
{
    int len = str_length(voteType);

    // free old voteType
    free(vote->voteType);

    // allocate and copy new one
    vote->voteType = (char *)malloc((len + 1) * sizeof(char));
    str_copy(vote->voteType, voteType);
}

//=== OPERATION ===

void displayVote(Vote vote)
{
    printf("User ID     : %s\n", vote.userId);
    printf("Target Type : %s\n", vote.targetType);
    printf("Target ID   : %s\n", vote.targetId);
    printf("Vote Type   : %s\n", vote.voteType);
}

void freeVote(Vote vote)
{
    free(vote.userId);
    free(vote.targetType);
    free(vote.targetId);
    free(vote.voteType);
}
