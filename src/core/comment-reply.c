#include <stdio.h>
#include <stdlib.h>
#include "core/comment-reply.h"
#include "utils/wordutils.h"

void commentReply(char *postID, int commentID)
{
    printf("Masukkan isi komentar: ");
    STARTWORD(USER_INPUT, NULL, NULL);

    char comment[256];
    wordToString(&currentWord, comment, sizeof(comment));
    if (commentID == -1)
    {
        Comment commentNew;
        printf("Komentar berhasil ditambahkan ke post %s", postID);
    }
}