#include <stdio.h>
#include <stdlib.h>
#include "core/save-and-load.h"


/*
gcc -o c src/core/save-and-load.c src/adt/adt-graph/adt-graph.c src/adt/adt-tree/adt-tree.c src/adt/adt-list-linier/list-linier.c src/utils/mesin/mesinkata.c src/utils/mesin/mesinkarakter.c src/utils/string/stringConcat.c src/utils/string/stringOperation.c src/adt/adt-sederhana/post.c src/adt/adt-sederhana/comment.c src/adt/adt-sederhana/subgroddit.c src/adt/adt-sederhana/vote.c src/adt/adt-sederhana/social.c src/adt/adt-sederhana/user.c src/adt/adt-sederhana/datetime.c src/driver/core/driver-save-and-load/driver-save-and-load.c src/utils/stringutils.c src/core/database.c -I src/header -g
*/
int main(){
    List treeOfComments; 
    List listOfPost; 
    Graph listOfSocial;
    List listOfSubgroddit;
    List listOfUser;
    List listOfVote;

    CreateList (&listOfPost);
    CreateList (&listOfPost);
    listOfSocial = createGraph(0);
    CreateList (&listOfSubgroddit);
    CreateList (&listOfUser);
    CreateList (&listOfVote);
    CreateList (&treeOfComments);

    char *folderName = "/home/celtors/Programming/C-Project/if2110-tubes-2025-k02-k-1/src/driver/core/driver-save-and-load/config";
    load(folderName, &treeOfComments, &listOfPost, &listOfSocial, &listOfSubgroddit, &listOfUser, &listOfVote);

    printf("=== listOfComment ===\n");
    displayList(treeOfComments);
    
    printf("=== listOfPost ===\n");
    displayList(listOfPost);
    
    printf("=== listOfSocial ===\n");
    printGraph(listOfSocial);
    printMatrix(listOfSocial);

    printf("=== listOfSubgroddit ===\n");
    displayList(listOfSubgroddit);
    
    printf("=== listOfUser ===\n");
    displayList(listOfUser);
    
    printf("=== listofVote ===\n");
    displayList(listOfVote);

    char *saveFolder = "/home/celtors/Programming/C-Project/if2110-tubes-2025-k02-k-1/src/driver/core/driver-save-and-load/saved-config";
    save(saveFolder, treeOfComments, listOfPost, listOfSocial, listOfSubgroddit, listOfUser, listOfVote);
}