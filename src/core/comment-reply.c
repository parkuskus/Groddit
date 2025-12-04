#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "core/comment-reply.h"

#include "adt/adt-tree/adt-tree.h"
#include "header/utils/mesin/mesinkata.h"
#include "header/utils/wordutils.h"
#include "header/core/database.h"
#include "header/core/save-and-load.h"

// traverse tree to check uniqueness: return true if unique (not found)
boolean isUniqueCommentID(int commentID, Tree *commentTree)
{
    if (commentTree == NULL)
        return true;

    // stackless recursive traversal
    if (commentTree->data.commentId == commentID)
        return false;
    for (int i = 0; i < commentTree->numChildren; ++i)
    {
        if (!isUniqueCommentID(commentID, commentTree->children[i]))
            return false;
    }
    return true;
}

boolean isExistPostID(char *postID, PostList p)
{
    List l = p.postList;
    while (l != NULL)
    {
        if (strcmp(l->info.Element.post.postId, postID) == 0)
            return true;
        l = NEXT(l);
    }
    return false;
}

// return new unique comment id (max existing id + 1)
static int findMaxCommentId(Tree *T)
{
    if (T == NULL)
        return 0;
    int max = T->data.commentId;
    for (int i = 0; i < T->numChildren; ++i)
    {
        int m = findMaxCommentId(T->children[i]);
        if (m > max)
            max = m;
    }
    return max;
}

int generateCommentID(Tree *commentTree)
{
    int max = findMaxCommentId(commentTree);
    return max + 1;
}

void addCommentList(Comment commentNew, Tree **commentTree)
{
    if (commentTree == NULL)
        return;

    // ensure root exists: use a dummy root with commentId 0 if missing
    if (*commentTree == NULL)
    {
        Comment dummy = makeComment(0, "", "", -1, "ROOT", 0, 0);
        *commentTree = createTreeFromComment(dummy);
    }

    // If this is a top-level comment (parentCommentId == -1), attach to root
    if (commentNew.parentCommentId == -1)
    {
        addChildToTreeNode(*commentTree, commentNew);
        return;
    }

    // Otherwise, find parent by commentId and attach as child
    // recursive search
    Tree *stack[128];
    int sp = 0;
    stack[sp++] = *commentTree;
    while (sp > 0)
    {
        Tree *cur = stack[--sp];
        if (cur->data.commentId == commentNew.parentCommentId)
        {
            addChildToTreeNode(cur, commentNew);
            return;
        }
        for (int i = 0; i < cur->numChildren; ++i)
            stack[sp++] = cur->children[i];
    }

    // parent not found -> attach to root as fallback
    addChildToTreeNode(*commentTree, commentNew);
}

// helper not used in Tree-based implementation
boolean isParentIDinRemoveList(List removeList, Comment c)
{
    (void)removeList;
    (void)c;
    return false;
}

void deleteCommentList(int commentID, Tree **commentTree)
{
    if (commentTree == NULL || *commentTree == NULL)
        return;

    Tree *root = *commentTree;

    // If root itself is target, delete whole tree
    if (root->data.commentId == commentID)
    {
        deleteSubTree(root);
        *commentTree = NULL;
        return;
    }

    // Recursive helper to find and remove child with commentId
    for (int i = 0; i < root->numChildren; ++i)
    {
        if (root->children[i]->data.commentId == commentID)
        {
            // remove child i
            deleteSubTree(root->children[i]);
            // shift children
            for (int j = i; j < root->numChildren - 1; ++j)
                root->children[j] = root->children[j + 1];
            root->numChildren--;
            if (root->numChildren == 0)
            {
                free(root->children);
                root->children = NULL;
            }
            else
            {
                root->children = realloc(root->children, root->numChildren * sizeof(Tree *));
            }
            return;
        }
        // recurse into child
        deleteCommentList(commentID, &root->children[i]);
    }
}

void deleteCommentsByPostId(char *postID, Tree **commentTree)
{
    if (commentTree == NULL || *commentTree == NULL || postID == NULL)
        return;

    Tree *root = *commentTree;

    int toDelete[1024];
    int deleteCount = 0;

    Tree *stack[512];
    int sp = 0;
    stack[sp++] = root;

    while (sp > 0)
    {
        Tree *cur = stack[--sp];
        if (cur != NULL)
        {
            if (cur->data.commentId != 0 && cur->data.postId != NULL && strcmp(cur->data.postId, postID) == 0)
            {
                if (deleteCount < 1024)
                {
                    toDelete[deleteCount++] = cur->data.commentId;
                }
            }
            for (int i = 0; i < cur->numChildren; ++i)
            {
                if (sp < 512)
                    stack[sp++] = cur->children[i];
            }
        }
    }

    for (int i = 0; i < deleteCount; ++i)
    {
        deleteCommentList(toDelete[i], commentTree);
    }
}

void addCommentReply(char *postID, int commentID, User creatorCredential, Tree **commentTree, PostList postList)
{
    printf("Masukkan isi komentar: ");
    STARTWORD(USER_INPUT, NULL, NULL);

    char comment[1024];
    comment[0] = '\0';
    Comment commentNew;
    int commentIDNew;
    // collect words until MARK is reached to allow multi-word comments
    if (!EndWord)
    {
        char buf[256];
        wordToString(&currentWord, buf, sizeof(buf));
        strcpy(comment, buf);
        while (!EndWord)
        {
            ADVWORD();
            if (!EndWord)
            {
                wordToString(&currentWord, buf, sizeof(buf));
                strcat(comment, " ");
                strcat(comment, buf);
            }
        }
    }
    else
    {
        comment[0] = '\0';
    }
    commentIDNew = generateCommentID(*commentTree);

    if (commentID == -1)
    {
        if (!isExistPostID(postID, postList))
        {
            printf("Post yang anda masukkan tidak ada!\n");
            printf("Silahkan masukkan Post ID yang valid\n");
        }
        else
        {
            commentNew = makeComment(commentIDNew, postID, creatorCredential.userId, -1, comment, 0, 0);
            addCommentList(commentNew, commentTree);
            printf("Komentar berhasil ditambahkan ke post %s\n", postID);
        }
    }
    else
    {
        if (!isExistPostID(postID, postList))
        {
            printf("Post yang anda masukkan tidak ada!\n");
            printf("Silahkan masukkan Post ID yang valid\n");
        }
        else if (isUniqueCommentID(commentID, *commentTree))
        {
            printf("Comment yang anda masukkan tidak ada!\n");
            printf("Silahkan masukkan comment ID yang valid\n");
        }
        else
        {
            // find the parent comment to ensure it exists and belongs to the same post
            // search tree for parent comment by id
            Tree *stack[256];
            int sp = 0;
            Tree *parentNode = NULL;
            if (commentTree != NULL && *commentTree != NULL)
                stack[sp++] = *commentTree;
            while (sp > 0)
            {
                Tree *cur = stack[--sp];
                if (cur->data.commentId == commentID)
                {
                    parentNode = cur;
                    break;
                }
                for (int i = 0; i < cur->numChildren; ++i)
                    stack[sp++] = cur->children[i];
            }
            Comment parentComment;
            boolean parentFound = false;
            if (parentNode != NULL)
            {
                parentComment = parentNode->data;
                parentFound = true;
            }
            if (!parentFound)
            {
                printf("Comment yang anda masukkan tidak ada!\n");
                printf("Silahkan masukkan comment ID yang valid\n");
            }
            else if (strcmp(parentComment.postId, postID) != 0)
            {
                // Parent belongs to a different post — reject
                printf("Parent comment tidak berada pada post yang sama.\n");
                printf("Silahkan gunakan Post ID yang sama dengan parent comment\n");
            }
            else
            {
                // Use parent's postId to guarantee consistency
                commentNew = makeComment(commentIDNew, parentComment.postId, creatorCredential.userId, commentID, comment, 0, 0);
                addCommentList(commentNew, commentTree);
                printf("Komentar berhasil ditambahkan ke post %s\n", parentComment.postId);
            }
        }
    }
}

void deleteCommentReply(char *postID, int commentID, User creatorCredential, Tree **commentTree, PostList postList)
{
    // case when POST ID does not exist
    if (!isExistPostID(postID, postList))
    {
        printf("Post yang anda masukkan tidak ada!\n");
        printf("Silahkan masukkan Post ID yang valid\n");
    }
    else
    {
        // case when COMMENT ID does not exist
        if (isUniqueCommentID(commentID, *commentTree))
        {
            printf("Comment yang anda masukkan tidak ada!\n");
            printf("Silahkan masukkan comment ID yang valid\n");
        }
        else
        {
            // Verify that the requester is the author of the comment
            // search tree to find target comment
            Tree *stack[256];
            int sp = 0;
            Tree *targetNode = NULL;
            if (commentTree != NULL && *commentTree != NULL)
                stack[sp++] = *commentTree;
            while (sp > 0)
            {
                Tree *cur = stack[--sp];
                if (cur->data.commentId == commentID)
                {
                    targetNode = cur;
                    break;
                }
                for (int i = 0; i < cur->numChildren; ++i)
                    stack[sp++] = cur->children[i];
            }
            Comment target;
            boolean found = false;
            if (targetNode != NULL)
            {
                target = targetNode->data;
                found = true;
            }
            if (!found)
            {
                printf("Comment yang anda masukkan tidak ada!\n");
                printf("Silahkan masukkan comment ID yang valid\n");
                return;
            }

            if (strcmp(target.authorId, creatorCredential.userId) != 0)
            {
                printf("Anda tidak berhak menghapus komentar ini.\n");
                return;
            }

            deleteCommentList(commentID, commentTree);
            printf("Komentar #%d dan semua reply di bawahnya berhasil dihapus.\n", commentID);
        }
    }
}
void handleComment()
{
    STARTWORD(USER_INPUT, NULL, NULL);
    if (EndWord)
    {
        printf("Missing arguments. Usage: COMMENT <POST_ID> <COMMENT_ID>\n");
        return;
    }

    char postID[256];
    wordToString(&currentWord, postID, sizeof(postID));

    ADVWORD();
    if (EndWord)
    {
        printf("Missing comment ID. Usage: COMMENT <POST_ID> <COMMENT_ID>\n");
        return;
    }

    char cidStr[64];
    wordToString(&currentWord, cidStr, sizeof(cidStr));
    int cid = atoi(cidStr);

    if (!DB_SESSION.isLoggedIn)
    {
        printf("Anda harus login untuk menambahkan komentar\n");
        return;
    }

    PostList tmp;
    tmp.postList = DB_POSTS.postList;
    addCommentReply(postID, cid, DB_SESSION.LoggedUser, &DB_COMMENTS.commentTree, tmp);
}

void handleDeleteComment()
{
    STARTWORD(USER_INPUT, NULL, NULL);
    if (EndWord)
    {
        printf("Missing arguments. Usage: DELETE_COMMENT <POST_ID> <COMMENT_ID>\n");
        return;
    }

    char postID[256];
    wordToString(&currentWord, postID, sizeof(postID));

    ADVWORD();
    if (EndWord)
    {
        printf("Missing comment ID. Usage: DELETE_COMMENT <POST_ID> <COMMENT_ID>\n");
        return;
    }

    char cidStr[64];
    wordToString(&currentWord, cidStr, sizeof(cidStr));
    int cid = atoi(cidStr);

    if (!DB_SESSION.isLoggedIn)
    {
        printf("Anda harus login untuk menghapus komentar\n");
        return;
    }

    PostList tmp;
    tmp.postList = DB_POSTS.postList;
    deleteCommentReply(postID, cid, DB_SESSION.LoggedUser, &DB_COMMENTS.commentTree, tmp);
}

//=== request change ===
//=== Add Comment into DB ===
/*Buat ngehandle add to list*/
// void addCommentIntoDB(Comment comment, List *ListOfTreeComment){
//     if (getParentCommentId(comment) == -1){
//         Tree *treeC;
//         treeC = createTreeFromComment(comment);

//         ElType newElmt;
//         newElmt.data_type = ENUM_TYPE_TREE_PTR;
//         newElmt.Element.treePtr = treeC;
        
//         insertLast(ListOfTreeComment, newElmt);
//     }else{
//         Tree *parentTree;
//         int idx = findIdxCommentinList(*ListOfTreeComment, comment.commentId, comment.postId, &parentTree);
//         if (idx != -1){
//             addChildToTreeNode(parentTree, comment);
//         }
//     }
// }


// void addCommentToListOfTree(char *postID, int commentID, User creatorCredential, Tree **commentTree, List listofPost, List *listOfTree)
// {
//     printf("Masukkan isi komentar: ");
//     STARTWORD(USER_INPUT, NULL, NULL);

//     char comment[1024];
//     comment[0] = '\0';
//     Comment commentNew;
//     int commentIDNew;
//     // collect words until MARK is reached to allow multi-word comments
//     if (!EndWord)
//     {
//         char buf[256];
//         wordToString(&currentWord, buf, sizeof(buf));
//         strcpy(comment, buf);
//         while (!EndWord)
//         {
//             ADVWORD();
//             if (!EndWord)
//             {
//                 wordToString(&currentWord, buf, sizeof(buf));
//                 strcat(comment, " ");
//                 strcat(comment, buf);
//             }
//         }
//     }
//     else
//     {
//         comment[0] = '\0';
//     }

//     Address p = *listOfTree;
//     int maxId;
//     maxId = -1;
//     while (p != NULL){
//         if (myStrCmp(INFO(p).Element.treePtr->data.postId, postID) == 0){
//             if (maxId < generateCommentID(INFO(p).Element.treePtr)){
//                 maxId = generateCommentID(INFO(p).Element.treePtr);
//             }
//         }
//         p = NEXT(p);
//     }

//     commentIDNew = maxId;

//     if (commentID == -1)
//     {
//         if (!isExistPostID(postID, postList))
//         {
//             printf("Post yang anda masukkan tidak ada!\n");
//             printf("Silahkan masukkan Post ID yang valid\n");
//         }
//         else
//         {
//             commentNew = makeComment(commentIDNew, postID, creatorCredential.userId, -1, comment, 0, 0);
//             addCommentToListOfTree(comment,postID, DB_SESSION.LoggedUser, listOfTree, , DB_COMMENTS.commentTree);
//             printf("Komentar berhasil ditambahkan ke post %s\n", postID);
//         }
//     }
//     else
//     {
//         if (!isExistPostID(postID, postList))
//         {
//             printf("Post yang anda masukkan tidak ada!\n");
//             printf("Silahkan masukkan Post ID yang valid\n");
//         }
//         else if (isUniqueCommentID(commentID, *commentTree))
//         {
//             printf("Comment yang anda masukkan tidak ada!\n");
//             printf("Silahkan masukkan comment ID yang valid\n");
//         }
//         else
//         {
//             // find the parent comment to ensure it exists and belongs to the same post
//             // search tree for parent comment by id
//             Tree *stack[256];
//             int sp = 0;
//             Tree *parentNode = NULL;
//             if (commentTree != NULL && *commentTree != NULL)
//                 stack[sp++] = *commentTree;
//             while (sp > 0)
//             {
//                 Tree *cur = stack[--sp];
//                 if (cur->data.commentId == commentID)
//                 {
//                     parentNode = cur;
//                     break;
//                 }
//                 for (int i = 0; i < cur->numChildren; ++i)
//                     stack[sp++] = cur->children[i];
//             }
//             Comment parentComment;
//             boolean parentFound = false;
//             if (parentNode != NULL)
//             {
//                 parentComment = parentNode->data;
//                 parentFound = true;
//             }
//             if (!parentFound)
//             {
//                 printf("Comment yang anda masukkan tidak ada!\n");
//                 printf("Silahkan masukkan comment ID yang valid\n");
//             }
//             else if (strcmp(parentComment.postId, postID) != 0)
//             {
//                 // Parent belongs to a different post — reject
//                 printf("Parent comment tidak berada pada post yang sama.\n");
//                 printf("Silahkan gunakan Post ID yang sama dengan parent comment\n");
//             }
//             else
//             {
//                 // Use parent's postId to guarantee consistency
//                 commentNew = makeComment(commentIDNew, parentComment.postId, creatorCredential.userId, commentID, comment, 0, 0);
//                 addCommentList(commentNew, commentTree);
//                 printf("Komentar berhasil ditambahkan ke post %s\n", parentComment.postId);
//             }
//         }
//     }
// }
