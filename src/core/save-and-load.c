#include "core/save-and-load.h"
#include <stdio.h>
#include <stdlib.h>

Tree *loadTreeFromCSV(const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) {
        printf("Error: file tidak ditemukan!\n");
        return NULL;
    }

    // Skip header line
    char header[512];
    fgets(header, sizeof(header), f);

    Tree *root = createTree("");

    typedef struct {
        Comment c;
        Tree *node;
    } CommentNode;

    CommentNode *nodes = NULL;
    int nodeCount = 0;

    char line[1024];
    while (fgets(line, sizeof(line), f)) {
        if (line[0] == '\n' || line[0] == '\0') continue;

        STARTWORD(STRING_INPUT, line, NULL);

        // comment_id
        int comment_id = atoi(currentWord.TabWord);

        // post_id
        ADVWORD();
        char post_id[32];
        str_copy(post_id, currentWord.TabWord);

        // author_id
        ADVWORD();
        char author_id[32];
        str_copy(author_id, currentWord.TabWord);

        // parent_comment_id
        ADVWORD();
        int parent_comment_id = atoi(currentWord.TabWord);

        // content
        ADVWORD();
        char content[512];
        str_copy(content, currentWord.TabWord);

        // upvotes
        ADVWORD();
        int upvotes = atoi(currentWord.TabWord);

        // downvotes
        ADVWORD();
        int downvotes = atoi(currentWord.TabWord);

        Comment c = makeComment(comment_id, post_id, author_id, parent_comment_id, content, upvotes, downvotes);
        Tree *node = createTreeFromComment(c);

        nodes = realloc(nodes, (nodeCount + 1) * sizeof(CommentNode));
        nodes[nodeCount].c = c;
        nodes[nodeCount].node = node;
        nodeCount++;
    }

    fclose(f);

    for (int i = 0; i < nodeCount; i++) {
        int parent_id = nodes[i].c.parentCommentId;
        if (parent_id == -1) {
            addChildToTreeNode(root, nodes[i].c);
        } else {
            for (int j = 0; j < nodeCount; j++) {
                if (nodes[j].c.commentId == parent_id) {
                    addChildToTreeNode(nodes[j].node, nodes[i].c);
                    break;
                }
            }
        }
    }

    Tree *finalRoot = root;
    if (root->numChildren == 1) {
        finalRoot = root->children[0];
        free(root->children);
        free(root);
    }

    free(nodes);
    return finalRoot;
}

void load (
    char *folderName, 
    Tree **treeOfComment, 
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
    char commentPath[256];

    struct stat buff;
    int signal = stat(folderName, &buff);
    if (signal + 1){
        FILE *commentConf;
        FILE *postConf;
        FILE *socialConf;
        FILE *subgrodditConf;
        FILE *userConf;
        FILE *voteConf;
        
        strConcat(folderName, commentDir, commentPath);
        commentConf    = fopen(commentPath, "r");
        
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
            printf("File gagal dimuat.");
            return;
        }
        //Tipe data perantara untuk pengambilan data untuk keseluruhan file
        ElType load;
        DateTime created_at;
        int year, month, date, hour, minutes, second;

        //=== LOAD COMMENT ===
        // STARTWORD(FILE_INPUT, NULL,commentConf);
        *treeOfComment = loadTreeFromCSV(commentPath);

        //=== LOAD POST ===
        STARTWORD(FILE_INPUT, NULL, postConf);

        char *post_id = malloc(256);
        char *subgroddit_id = malloc(256);
        char *author_id = malloc(256);
        char *title = malloc(256);
        char *content = malloc(256);

        int upvotes,downvotes, accUpV, accDownV;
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
        load.data_type = ENUM_TYPE_SUBGGRODDIT;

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

#include "core/save-and-load.h"
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include "utils/string/stringConcat.h"
#include "utils/mesin/mesinkata.h"

// Helper function to convert integer to Word (string)
Word intToWord(int num) {
    Word result;
    result.Length = 0;
    
    // Handle negative numbers
    if (num < 0) {
        result.TabWord[result.Length++] = '-';
        num = -num;
    }
    
    // Handle zero
    if (num == 0) {
        result.TabWord[result.Length++] = '0';
        result.TabWord[result.Length] = '\0';
        return result;
    }
    
    // Store digits in reverse order
    char temp[20];
    int i = 0;
    while (num > 0) {
        temp[i++] = (num % 10) + '0';
        num /= 10;
    }
    
    // Reverse to get correct order
    for (int j = i - 1; j >= 0; j--) {
        result.TabWord[result.Length++] = temp[j];
    }
    result.TabWord[result.Length] = '\0';
    
    return result;
}

// Helper function to convert Word to C string
void wordToString(const Word *word, char *str) {
    for (int i = 0; i < word->Length; i++) {
        str[i] = word->TabWord[i];
    }
    str[word->Length] = '\0';
}

// Helper function to format datetime using Word
void formatDateTimeWord(char *buffer, DateTime dt) {
    Word yearWord = intToWord(dt.tm_year + 1900);
    Word monthWord = intToWord(dt.tm_mon + 1);
    Word dayWord = intToWord(dt.tm_mday);
    Word hourWord = intToWord(dt.tm_hour);
    Word minuteWord = intToWord(dt.tm_min);
    Word secondWord = intToWord(dt.tm_sec);
    
    int pos = 0;
    
    // Year
    for (int i = 0; i < yearWord.Length; i++) {
        buffer[pos++] = yearWord.TabWord[i];
    }
    buffer[pos++] = '-';
    
    // Month (with leading zero if needed)
    if (monthWord.Length == 1) {
        buffer[pos++] = '0';
    }
    for (int i = 0; i < monthWord.Length; i++) {
        buffer[pos++] = monthWord.TabWord[i];
    }
    buffer[pos++] = '-';
    
    // Day (with leading zero if needed)
    if (dayWord.Length == 1) {
        buffer[pos++] = '0';
    }
    for (int i = 0; i < dayWord.Length; i++) {
        buffer[pos++] = dayWord.TabWord[i];
    }
    buffer[pos++] = ' ';
    
    // Hour (with leading zero if needed)
    if (hourWord.Length == 1) {
        buffer[pos++] = '0';
    }
    for (int i = 0; i < hourWord.Length; i++) {
        buffer[pos++] = hourWord.TabWord[i];
    }
    buffer[pos++] = ':';
    
    // Minute (with leading zero if needed)
    if (minuteWord.Length == 1) {
        buffer[pos++] = '0';
    }
    for (int i = 0; i < minuteWord.Length; i++) {
        buffer[pos++] = minuteWord.TabWord[i];
    }
    buffer[pos++] = ':';
    
    // Second (with leading zero if needed)
    if (secondWord.Length == 1) {
        buffer[pos++] = '0';
    }
    for (int i = 0; i < secondWord.Length; i++) {
        buffer[pos++] = secondWord.TabWord[i];
    }
    
    buffer[pos] = '\0';
}

// Helper function to save tree recursively to CSV
void saveTreeToCSVHelper(Tree *node, FILE *f, int parent_id) {
    if (node == NULL) return;
    
    // Save current node
    Comment c = node->data;
    fprintf(f, "%d,%s,%s,%d,%s,%d,%d\n",
            c.commentId,
            c.postId,
            c.authorId,
            parent_id,
            c.content,
            c.upvotes,
            c.downvotes);
    
    // Save children with current node as parent
    for (int i = 0; i < node->numChildren; i++) {
        saveTreeToCSVHelper(node->children[i], f, c.commentId);
    }
}

void saveTreeToCSV(Tree *tree, const char *filename) {
    FILE *f = fopen(filename, "w");
    if (!f) {
        printf("Error: Cannot open file %s for writing\n", filename);
        return;
    }
    
    // Write header
    fprintf(f, "comment_id,post_id,author_id,parent_comment_id,content,upvotes,downvotes\n");
    
    // If tree has empty content (artificial root), save all its children as roots
    if (tree->data.content[0] == '\0') {
        for (int i = 0; i < tree->numChildren; i++) {
            saveTreeToCSVHelper(tree->children[i], f, -1);
        }
    } else {
        // Save as single root
        saveTreeToCSVHelper(tree, f, -1);
    }
    
    fclose(f);
}

// Helper function to save users to CSV
void saveUsersToCSV(List listOfUser, const char *filename) {
    FILE *f = fopen(filename, "w");
    if (!f) {
        printf("Error: Cannot open file %s for writing\n", filename);
        return;
    }
    
    // Write header
    fprintf(f, "user_id,username,password,karma,created_at\n");
    
    // Write all users
    Address p = listOfUser;
    while (p != NULL) {
        User user = INFO(p).Element.user;
        char datetime[20];
        formatDateTimeWord(datetime, user.createdAt);
        
        fprintf(f, "%s,%s,%s,%d,%s\n",
                user.userId,
                user.username,
                user.password,
                user.karma,
                datetime);
        
        p = p->next;
    }
    
    fclose(f);
}

// Helper function to save social graph to CSV
void saveSocialGraphToCSV(Graph graph, List listOfUser, const char *filename) {
    FILE *f = fopen(filename, "w");
    if (!f) {
        printf("Error: Cannot open file %s for writing\n", filename);
        return;
    }
    
    // Write header
    fprintf(f, "user_id_1,user_id_2\n");
    
    // First, count users
    int userCount = 0;
    Address p = listOfUser;
    while (p != NULL) {
        userCount++;
        p = p->next;
    }
    
    // Create an array to store user IDs for quick access
    char** userIDs = (char**)malloc(userCount * sizeof(char*));
    p = listOfUser;
    for (int i = 0; i < userCount; i++) {
        userIDs[i] = INFO(p).Element.user.userId;
        p = p->next;
    }
    
    // Write all edges
    for (int i = 0; i < graph.numVertex; i++) {
        for (int j = 0; j < graph.numVertex; j++) {
            if (graph.matriksTetangga[i][j] == 1) {
                char vertex_char_i = graph.daftarVertex[i];
                char vertex_char_j = graph.daftarVertex[j];
                
                // Convert char to index
                int idx_i = vertex_char_i - '0';
                int idx_j = vertex_char_j - '0';
                
                if (idx_i >= 0 && idx_i < userCount && idx_j >= 0 && idx_j < userCount) {
                    fprintf(f, "%s,%s\n", userIDs[idx_i], userIDs[idx_j]);
                }
            }
        }
    }
    
    free(userIDs);
    fclose(f);
}

void save(
    char *folderName, 
    Tree treeOfComment, 
    List listOfPost, 
    Graph graphOfSocial,
    List listOfSubgroddit,
    List listOfUser,
    List listOfVote
) {
    // Check if folder exists, create if not
    struct stat st = {0};
    if (stat(folderName, &st) == -1) {
        mkdir(folderName, 0700);
        printf("Created folder: %s\n", folderName);
    }
    
    // Define file paths
    char commentPath[256];
    char postPath[256];
    char socialPath[256];
    char subgrodditPath[256];
    char userPath[256];
    char votePath[256];
    
    strConcat(folderName, "/comment.csv", commentPath);
    strConcat(folderName, "/post.csv", postPath);
    strConcat(folderName, "/social.csv", socialPath);
    strConcat(folderName, "/subgroddit.csv", subgrodditPath);
    strConcat(folderName, "/user.csv", userPath);
    strConcat(folderName, "/voting.csv", votePath);
    
    // 1. Save Comments
    printf("Saving comments to %s...\n", commentPath);
    saveTreeToCSV(&treeOfComment, commentPath);
    
    // 2. Save Posts
    printf("Saving posts to %s...\n", postPath);
    FILE *postFile = fopen(postPath, "w");
    if (postFile) {
        // Write header
        fprintf(postFile, "post_id,subgroddit_id,author_id,title,content,created_at,upvotes,downvotes\n");
        
        Address p = listOfPost;
        while (p != NULL) {
            Post post = INFO(p).Element.post;
            
            // Format datetime
            char datetime[20];
            formatDateTimeWord(datetime, post.createdAt);
            
            fprintf(postFile, "%s,%s,%s,%s,%s,%s,%d,%d\n",
                    post.postId,
                    post.subgrodditId,
                    post.authorId,
                    post.title,
                    post.content,
                    datetime,
                    post.upvotes,
                    post.downvotes);
            
            p = p->next;
        }
        fclose(postFile);
        printf("Posts saved successfully\n");
    } else {
        printf("Error: Cannot open post file for writing\n");
    }
    
    // 3. Save Social Graph
    printf("Saving social graph to %s...\n", socialPath);
    saveSocialGraphToCSV(graphOfSocial, listOfUser, socialPath);
    printf("Social graph saved successfully\n");
    
    // 4. Save Subgroddits
    printf("Saving subgroddits to %s...\n", subgrodditPath);
    FILE *subgrodditFile = fopen(subgrodditPath, "w");
    if (subgrodditFile) {
        // Write header
        fprintf(subgrodditFile, "subgroddit_id,name\n");
        
        Address p = listOfSubgroddit;
        while (p != NULL) {
            Subgroddit sub = INFO(p).Element.subgroddit;
            fprintf(subgrodditFile, "%s,%s\n",
                    sub.subgrodditId,
                    sub.name);
            
            p = p->next;
        }
        fclose(subgrodditFile);
        printf("Subgroddits saved successfully\n");
    } else {
        printf("Error: Cannot open subgroddit file for writing\n");
    }
    
    // 5. Save Users
    printf("Saving users to %s...\n", userPath);
    saveUsersToCSV(listOfUser, userPath);
    printf("Users saved successfully\n");
    
    // 6. Save Votes
    printf("Saving votes to %s...\n", votePath);
    FILE *voteFile = fopen(votePath, "w");
    if (voteFile) {
        // Write header
        fprintf(voteFile, "user_id,target_type,target_id,vote_type\n");
        
        Address p = listOfVote;
        while (p != NULL) {
            Vote vote = INFO(p).Element.vote;
            fprintf(voteFile, "%s,%s,%s,%s\n",
                    vote.userId,
                    vote.targetType,
                    vote.targetId,
                    vote.voteType);
            
            p = p->next;
        }
        fclose(voteFile);
        printf("Votes saved successfully\n");
    } else {
        printf("Error: Cannot open vote file for writing\n");
    }
    
    printf("=== Save completed successfully! ===\n");
}

// void save (
//     char *folderName, 
//     Tree treeOfComment, 
//     List listOfPost, 
//     Graph graphOfSocial,
//     List listOfSubgroddit,
//     List listOfUser,
//     List listOfVote
// );


