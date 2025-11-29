#include "adt/adt-sederhana/social.h"
#include <stdlib.h>
#include <stdio.h>

//=== KONSTRUKTOR ===
Social makeSocial(
    char *followerId,
    char *followingId)
{
    Social s;

    int len;

    // followerId
    len = str_length(followerId);
    s.followerId = malloc(len + 1);
    str_copy(s.followerId, followerId);

    // followingId
    len = str_length(followingId);
    s.followingId = malloc(len + 1);
    str_copy(s.followingId, followingId);

    return s;
}

//=== GETTER ===
char *getSocialFollowingId(Social social)
{
    return social.followingId;
}

char *getSocialFollowerId(Social social)
{
    return social.followerId;
}

//=== OPERATION ===
void displaySocial(Social social)
{
    printf("Follower ID  : %s\n", social.followerId);
    printf("Following ID : %s\n", social.followingId);
}

void freeSocial(Social social)
{
    free(social.followerId);
    free(social.followingId);
}
