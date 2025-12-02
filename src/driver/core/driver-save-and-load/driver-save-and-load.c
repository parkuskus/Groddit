#include <stdio.h>
#include <stdlib.h>
#include "core/save-and-load.h"


/*
gcc -o c src/core/save-and-load.c src/adt/adt-list-linier/list-linier.c src/utils/mesin/mesinkata.c src/utils/mesin/mesinkarakter.c src/utils/string/stringConcat.c src/utils/string/stringOperation.c src/adt/adt-sederhana/post.c src/adt/adt-sederhana/comment.c src/adt/adt-sederhana/subgroddit.c src/adt/adt-sederhana/vote.c src/adt/adt-sederhana/social.c src/adt/adt-sederhana/user.c src/adt/adt-sederhana/datetime.c src/driver/core/driver-save-and-load/driver-save-and-load.c -I src/header -g
*/
int main(){
    List listOfPost;
    CreateList (&listOfPost);
    char *folderName = "/home/celtors/Programming/C-Project/if2110-tubes-2025-k02-k-1/src/driver/core/driver-save-and-load/config";
    load(folderName, NULL, &listOfPost, NULL, NULL, NULL, NULL);
    displayList(listOfPost);
}