#include "core/save-and-load.h"
#include <stdio.h>
#include <stdlib.h>

boolean findCommentInTree(Tree *tree, int comment_id, Tree **addressOfTree){
    if (tree == NULL){
        *addressOfTree = NULL;
        return false;
    } 
    if (tree->data.commentId == comment_id){
        *addressOfTree = tree;
        return true;
    }else{//id tidak ditemukan pada root
        if (tree->numChildren == 0) return false;
        else {//children ada
            int i = 0;
            while (i < tree->numChildren){
                if (findCommentInTree(tree->children[i], comment_id, addressOfTree)) return true;
                i++;
            }
            //tidak ditemukan id yang sama
            *addressOfTree = NULL;
            return false;
        }
    }
}

int findIdxCommentinList(List treeOfComments, int comment_id, char *comment_post_id, Tree **addressOfTree){
    Address p = treeOfComments;
    int idx = 0;
    while (p != NULL && idx < length(treeOfComments)){
        if (myStrCmp(INFO(p).Element.treePtr->data.postId, comment_post_id) == 0){
            //pada post yang sama di cek apakah ada comment_id yang dicari
            if (findCommentInTree(INFO(p).Element.treePtr, comment_id,addressOfTree)) return idx;   
        }
        p = NEXT(p);
        idx++;
    }
    //p == NULL, tidak ditemukan indeks yang cocok
    return -1;

}

void load (
    char *folderName, 
    List *treeOfComments, 
    List *listOfPost, 
    Graph *graphOfSocial,
    List *listOfSubgroddit,
    List *listOfUser,
    List *listOfVote
){
    char *commentDir = "/comment.csv";
    char *postDir = "/post.csv";
    char *socialDir = "/social.csv";
    char *subgrodditDir = "/subgroddit.csv";
    char *userDir = "/user.csv";
    char *voteDir = "/voting.csv";
    char path[256];
    char socialPath[256];
    char userPath[256];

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
        
        strConcat(folderName, socialDir, socialPath);
        socialConf     = fopen(socialPath, "r");
        
        strConcat(folderName, subgrodditDir, path);
        subgrodditConf = fopen(path, "r");
        
        strConcat(folderName, userDir, userPath);
        userConf       = fopen(userPath, "r");
        
        strConcat(folderName, voteDir, path);
        voteConf       = fopen(path, "r");
        
        if (commentConf     == NULL || 
            postConf        == NULL ||
            socialConf      == NULL ||
            subgrodditConf  == NULL ||
            userConf        == NULL ||
            voteConf        == NULL){
            printf("File gagal dimuat.\n");
            return;
        }
        //Tipe data perantara untuk pengambilan data untuk keseluruhan file
        ElType load;
        DateTime created_at;
        int year, month, date, hour, minutes, second;

        //=== LOAD COMMENT ===
        STARTWORD(FILE_INPUT, NULL,commentConf);
        load.data_type = ENUM_TYPE_TREE_PTR;

        Comment new_comment;
        int comment_id;
        char *post_id = malloc(256);
        char *author_id = malloc(256);
        int parent_comment_id;
        char *content = malloc(256);
        int upvotes, downvotes;

        for (int i = 0; i < 7; i++) ADVWORD();

        while(!EndWord){
            comment_id = atoi(currentWord.TabWord);
            ADVWORD();
            str_copy(post_id, currentWord.TabWord);
            ADVWORD();
            str_copy(author_id, currentWord.TabWord);
            ADVWORD();
            parent_comment_id = atoi(currentWord.TabWord);
            ADVWORD();
            str_copy(content, currentWord.TabWord);
            ADVWORD();
            upvotes = atoi(currentWord.TabWord);
            ADVWORD();
            downvotes = atoi(currentWord.TabWord);
            ADVWORD();

            
            if (parent_comment_id == -1) {
                new_comment = makeComment(comment_id, post_id, author_id, parent_comment_id, content, upvotes, downvotes);
                load.Element.treePtr = createTreeFromComment(new_comment);
                if (load.Element.treePtr != NULL){
                    insertLast(treeOfComments, load);
                }
            }
            else{
                Tree *mediaOfChangedTree;
                int idx = findIdxCommentinList(*treeOfComments, parent_comment_id, post_id, &mediaOfChangedTree);
                if (idx == -1){
                    printf("Parent dari comment tidak ditemukan tidak dapat memasukkan comment yang tidak memiliki parent, pastikan parent berada pada baris yang lebih awal dibandingkan child.\n");
                }else{
                    new_comment = makeComment(comment_id, post_id, author_id, parent_comment_id, content, upvotes, downvotes);
                    load.Element.treePtr = createTreeFromComment(new_comment);
                    addChildToTreeNode(mediaOfChangedTree, new_comment);
                    printf("Child Komentar dengan id %d ditambahkan pada komentar dengan id %d pada post %s.\n", getCommentId(new_comment), mediaOfChangedTree->data.commentId, mediaOfChangedTree->data.postId);
                }
            }
        }

        free(post_id);
        free(author_id);
        free(content);

        //=== LOAD POST ===
        STARTWORD(FILE_INPUT, NULL, postConf);

        post_id = malloc(256);
        char *subgroddit_id = malloc(256);
        author_id = malloc(256);
        char *title = malloc(256);
        content = malloc(256);

        load.data_type = ENUM_TYPE_POST;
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

            load.Element.post = makePost(post_id, subgroddit_id, author_id, title, content, created_at, upvotes, downvotes);
            insertLast(listOfPost, load);

        }

        free(post_id);
        free(subgroddit_id);
        free(author_id);
        free(title);
        free(content);

        //=== LOAD SOCIAL ===
        // STARTWORD(FILE_INPUT, NULL, socialConf);
        UserMapping map = loadUsers(userPath);
        *graphOfSocial = initGraphFromUserList(map);
        loadEdgesFromCSV(graphOfSocial, map, socialPath);
    

        //=== LOAD SUBGRODDIT ===
        STARTWORD(FILE_INPUT, NULL, subgrodditConf);
        subgroddit_id = malloc(256);
        char *name = malloc(256);
        load.data_type = ENUM_TYPE_SUBGRODDIT;

        if (currentWord.TabWord[0] == 's'){
            for (int i = 0; i < 2; i++) ADVWORD();
        }
        while (!EndWord){
            str_copy(subgroddit_id, currentWord.TabWord);
            ADVWORD();
            str_copy(name,currentWord.TabWord);
            ADVWORD();
           
            load.Element.subgroddit = makeSubgroddit(subgroddit_id, name);
            insertLast(listOfSubgroddit, load);

        }
        free(subgroddit_id);
        free(name);
    
        //=== LOAD USER ===
        STARTWORD(FILE_INPUT, NULL, userConf);
        char *user_id = malloc(256);
        char *username = malloc(256);
        char *password = malloc(256);
        int karma;
        load.data_type = ENUM_TYPE_USER;

        if (currentWord.TabWord[0] == 'u'){
            for (int i = 0; i < 5; i++) ADVWORD();
        }
        while (!EndWord){
            str_copy(user_id, currentWord.TabWord);
            ADVWORD();
            str_copy(username,currentWord.TabWord);
            ADVWORD();
            str_copy(password, currentWord.TabWord);
            ADVWORD();
            karma = atoi(currentWord.TabWord);
            ADVWORD();
            sscanf(currentWord.TabWord,"%d-%d-%d %d:%d:%d", &year, &month, &date, &hour, &minutes, &second);
            created_at = makeTime(date, month, year, hour, minutes, second);
            ADVWORD();

            load.Element.user = makeuser(user_id, username, password, karma, created_at);
            insertLast(listOfUser, load);
        }
        free(user_id);
        free(username);
        free(password);
    
        //=== LOAD VOTE ===
        STARTWORD(FILE_INPUT, NULL, voteConf);
        user_id = malloc(256);
        char *target_type = malloc(256);
        char *target_id = malloc(256);
        char *vote_type = malloc(256);
        load.data_type = ENUM_TYPE_VOTE;

        if (currentWord.TabWord[0] == 'u'){
            for (int i = 0; i < 4; i++) ADVWORD();
        }
        while (!EndWord){
            str_copy(user_id, currentWord.TabWord);
            ADVWORD();
            str_copy(target_type,currentWord.TabWord);
            ADVWORD();
            str_copy(target_id, currentWord.TabWord);
            ADVWORD();
            str_copy(vote_type,currentWord.TabWord);
            ADVWORD();
        
            load.Element.vote = makeVote(user_id, target_type, target_id, vote_type);
            insertLast(listOfVote, load);

        }

        free(user_id);
        free(target_type);
        free(target_id);
        free(vote_type);
    
        fclose(commentConf);
        fclose(postConf);
        fclose(socialConf);
        fclose(voteConf);
        fclose(subgrodditConf);
        fclose(userConf);

    }else{
        printf("Folder gagal dimuat.\n");
    }
}

Word intToWord(int num) {
    Word result;
    result.Length = 0;
    
    if (num < 0) {
        result.TabWord[result.Length++] = '-';
        num = -num;
    }
    
    if (num == 0) {
        result.TabWord[result.Length++] = '0';
        result.TabWord[result.Length] = '\0';
        return result;
    }
    
    char temp[20];
    int i = 0;
    while (num > 0) {
        temp[i++] = (num % 10) + '0';
        num /= 10;
    }
    
    for (int j = i - 1; j >= 0; j--) {
        result.TabWord[result.Length++] = temp[j];
    }
    result.TabWord[result.Length] = '\0';
    
    return result;
}


// Helper function to save tree recursively to CSV
// void saveTreeToCSVHelper(Tree *node, FILE *f, int parent_id) {
//     if (node == NULL) return;
    
//     Comment c = node->data;
//     fprintf(f, "%d,%s,%s,%d,%s,%d,%d\n",
//             c.commentId,
//             c.postId,
//             c.authorId,
//             parent_id,
//             c.content,
//             c.upvotes,
//             c.downvotes);
    
//     for (int i = 0; i < node->numChildren; i++) {
//         saveTreeToCSVHelper(node->children[i], f, c.commentId);
//     }
// }

// void saveTreeToCSV(Tree *tree, const char *filename) {
//     FILE *f = fopen(filename, "w");
//     if (!f) {
//         printf("Error: Cannot open file %s for writing\n", filename);
//         return;
//     }
    
//     fprintf(f, "comment_id,post_id,author_id,parent_comment_id,content,upvotes,downvotes\n");
    
//     if (tree->data.content[0] == '\0') {
//         for (int i = 0; i < tree->numChildren; i++) {
//             saveTreeToCSVHelper(tree->children[i], f, -1);
//         }
//     } else {
//         saveTreeToCSVHelper(tree, f, -1);
//     }
    
//     fclose(f);
// }

// // Fungsi bantu untuk memasukkkan Graph Social ke dalam CSV
// void saveSocialGraphToCSV(Graph graph, List listOfUser, const char *filename) {
//     FILE *f = fopen(filename, "w");
//     if (!f) {
//         printf("File %s tidak dapat dimuat untuk ditulis.\n", filename);
//         return;
//     }
    
//     fprintf(f, "user_id_1,user_id_2\n");
    
//     int userCount = 0;
//     Address p = listOfUser;
//     while (p != NULL) {
//         userCount++;
//         p = NEXT(p);
//     }
    
//     char** userIDs = (char**)malloc(userCount * sizeof(char*));
//     p = listOfUser;
//     for (int i = 0; i < userCount; i++) {
//         userIDs[i] = INFO(p).Element.user.userId;
//         p = NEXT(p);
//     }
    
//     for (int i = 0; i < graph.numVertex; i++) {
//         for (int j = 0; j < graph.numVertex; j++) {
//             if (graph.matriksTetangga[i][j] == 1) {
//                 char vertex_char_i = graph.daftarVertex[i];
//                 char vertex_char_j = graph.daftarVertex[j];
                
//                 int idx_i = vertex_char_i - '0';
//                 int idx_j = vertex_char_j - '0';
                
//                 if (idx_i >= 0 && idx_i < userCount && idx_j >= 0 && idx_j < userCount) {
//                     fprintf(f, "%s,%s\n", userIDs[idx_i], userIDs[idx_j]);
//                 }
//             }
//         }
//     }
    
//     free(userIDs);
//     fclose(f);
// }

// void save(
//     char *folderName, 
//     List treeOfComments, 
//     List listOfPost, 
//     Graph graphOfSocial,
//     List listOfSubgroddit,
//     List listOfUser,
//     List listOfVote
// ) {
//     struct stat st = {0};
//     if (stat(folderName, &st) == -1) {
//         mkdir(folderName, 0700);
//         printf("Created folder: %s\n", folderName);
//     }
    
//     char commentPath[256];
//     char postPath[256];
//     char socialPath[256];
//     char subgrodditPath[256];
//     char userPath[256];
//     char votePath[256];
    
//     strConcat(folderName, "/comment.csv", commentPath);
//     strConcat(folderName, "/post.csv", postPath);
//     strConcat(folderName, "/social.csv", socialPath);
//     strConcat(folderName, "/subgroddit.csv", subgrodditPath);
//     strConcat(folderName, "/user.csv", userPath);
//     strConcat(folderName, "/voting.csv", votePath);
    
//     // 1. Save Comments
//     printf("Saving comments to %s...\n", commentPath);
//     saveTreeToCSV(&treeOfComments, commentPath);
    
//     // 2. Save Posts
//     printf("Saving posts to %s...\n", postPath);
//     FILE *postFile = fopen(postPath, "w");
//     if (postFile) {
//         fprintf(postFile, "post_id,subgroddit_id,author_id,title,content,created_at,upvotes,downvotes\n");
        
//         Address p = listOfPost;
//         while (p != NULL) {
//             Post post = INFO(p).Element.post;
            
//             char datetime[20];
//             strftime(datetime, sizeof(datetime), "%Y-%m-%d %H:%M:%S", &post.createdAt);
            
//             fprintf(postFile, "%s,%s,%s,%s,%s,%s,%d,%d\n",
//                     post.postId,
//                     post.subgrodditId,
//                     post.authorId,
//                     post.title,
//                     post.content,
//                     datetime,
//                     post.upvotes,
//                     post.downvotes);
            
//             p = NEXT(p);
//         }
//         fclose(postFile);
//         printf("Posts saved successfully\n");
//     } else {
//         printf("Error: Cannot open post file for writing\n");
//     }
    
//     // 3. Save Social Graph
//     printf("Saving social graph to %s...\n", socialPath);
//     saveSocialGraphToCSV(graphOfSocial, listOfUser, socialPath);
//     printf("Social graph saved successfully\n");
    
//     // 4. Save Subgroddits
//     printf("Saving subgroddits to %s...\n", subgrodditPath);
//     FILE *subgrodditFile = fopen(subgrodditPath, "w");
//     if (subgrodditFile) {
//         fprintf(subgrodditFile, "subgroddit_id,name\n");
        
//         Address p = listOfSubgroddit;
//         while (p != NULL) {
//             Subgroddit sub = INFO(p).Element.subgroddit;
//             fprintf(subgrodditFile, "%s,%s\n",
//                     sub.subgrodditId,
//                     sub.name);
            
//             p = NEXT(p);
//         }
//         fclose(subgrodditFile);
//         printf("Subgroddits saved successfully\n");
//     } else {
//         printf("Error: Cannot open subgroddit file for writing\n");
//     }
    
//     // 5. Save Users
//     printf("Saving users to %s...\n", userPath);
//     FILE *userFile = fopen(userPath, "w");
//     if (!userFile) {
//         printf("File %s tidak dapat dimuat untuk ditulis.\n", userPath);
//     }else{
//         fprintf(userFile, "user_id,username,password,karma,created_at\n");
        
//         Address p = listOfUser;
//         while (p != NULL) {
//             User user = INFO(p).Element.user;
//             char datetime[20];
//             strftime(datetime, sizeof(datetime), "%Y-%m-%d %H:%M:%Y", &user.createdAt);
            
//             fprintf(userFile, "%s,%s,%s,%d,%s\n",
//                     user.userId,
//                     user.username,
//                     user.password,
//                     user.karma,
//                     datetime);
            
//             p = NEXT(p);
//         }
//         printf("Users saved successfully.\n");
//         fclose(userFile);
//     }
    
    

//     // 6. Save Votes
//     printf("Saving votes to %s...\n", votePath);
//     FILE *voteFile = fopen(votePath, "w");
//     if (voteFile) {
//         fprintf(voteFile, "user_id,target_type,target_id,vote_type\n");
        
//         Address p = listOfVote;
//         while (p != NULL) {
//             Vote vote = INFO(p).Element.vote;
//             fprintf(voteFile, "%s,%s,%s,%s\n",
//                     vote.userId,
//                     vote.targetType,
//                     vote.targetId,
//                     vote.voteType);
            
//             p = NEXT(p);
//         }
//         fclose(voteFile);
//         printf("Votes saved successfully\n");
//     } else {
//         printf("Error: Cannot open vote file for writing\n");
//     }
    
//     printf("=== Save completed successfully! ===\n");
// }



