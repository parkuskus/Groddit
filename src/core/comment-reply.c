#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "core/comment-reply.h"

#include "adt/adt-tree/adt-tree.h"
#include "header/utils/mesin/mesinkata.h"
#include "header/utils/wordutils.h"
#include "header/core/database.h"
#include "header/core/save-and-load.h"

// Check uniqueness across a list-of-tree: return true if unique (not found)
boolean isUniqueCommentID(int commentID, List *commentTreeList)
{
    if (commentTreeList == NULL)
        return true;
    List p = *commentTreeList;
    while (p != NULL)
    {
        if (p->info.data_type == ENUM_TYPE_TREE_PTR)
        {
            Tree *t = p->info.Element.treePtr;
            if (t == NULL)
            {
                p = NEXT(p);
                continue;
            }
            // stack traversal
            Tree *stack[1024];
            int sp = 0;
            stack[sp++] = t;
            while (sp > 0)
            {
                Tree *cur = stack[--sp];
                if (cur->data.commentId == commentID)
                    return false;
                for (int i = 0; i < cur->numChildren; ++i)
                    stack[sp++] = cur->children[i];
            }
        }
        p = NEXT(p);
    }
    return true;
}

boolean isExistPostID(char *postID, PostList p)
{
    List l = p.postList;
    while (l != NULL)
    {
        if (l->info.Element.post.postId != NULL && strcmp(l->info.Element.post.postId, postID) == 0)
            return true;
        l = NEXT(l);
    }
    return false;
}

// return max comment id inside a tree (0 if none)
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

int generateCommentID(List *commentTreeList, char *postId)
{
    // Always compute a global max across all trees so comment IDs are unique
    // across the entire comment database. The `postId` parameter is ignored
    // to prevent per-post duplicate IDs.
    int globalMax = 0;
    if (commentTreeList == NULL)
        return 1;
    List p = *commentTreeList;
    while (p != NULL)
    {
        if (p->info.data_type == ENUM_TYPE_TREE_PTR)
        {
            Tree *t = p->info.Element.treePtr;
            if (t != NULL)
            {
                int m = findMaxCommentId(t);
                if (m > globalMax)
                    globalMax = m;
            }
        }
        p = NEXT(p);
    }
    return globalMax + 1;
}

// Add comment to a list-of-tree structure. Create tree root for post if missing.
void addCommentList(Comment commentNew, List *commentTreeList)
{
    if (commentTreeList == NULL)
        return;

    // Find tree node for the post
    List p = *commentTreeList;
    Address found = NULL;
    while (p != NULL)
    {
        if (p->info.data_type == ENUM_TYPE_TREE_PTR && p->info.Element.treePtr != NULL && p->info.Element.treePtr->data.postId != NULL && strcmp(p->info.Element.treePtr->data.postId, commentNew.postId) == 0)
        {
            found = p;
            break;
        }
        p = NEXT(p);
    }

    if (found == NULL)
    {
        // create new tree root for this post
        Comment dummy = makeComment(0, commentNew.postId, "", -1, "ROOT", 0, 0);
        Tree *newRoot = createTreeFromComment(dummy);
        if (commentNew.parentCommentId == -1)
        {
            addChildToTreeNode(newRoot, commentNew);
        }
        else
        {
            // parent unknown, attach as top-level
            addChildToTreeNode(newRoot, commentNew);
        }
        ElType e;
        e.data_type = ENUM_TYPE_TREE_PTR;
        e.Element.treePtr = newRoot;
        insertLast(commentTreeList, e);
        return;
    }

    Tree *root = found->info.Element.treePtr;
    if (root == NULL)
        return;

    if (commentNew.parentCommentId == -1)
    {
        addChildToTreeNode(root, commentNew);
        return;
    }

    // find parent in this tree
    Tree *stack[1024];
    int sp = 0;
    stack[sp++] = root;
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

    // parent not found -> attach to root
    addChildToTreeNode(root, commentNew);
}

// helper not used in Tree-based implementation
boolean isParentIDinRemoveList(List removeList, Comment c)
{
    (void)removeList;
    (void)c;
    return false;
}

// Remove direct child (with id == commentID) from parent node and free its subtree.
// Returns true if a direct child was removed.
static boolean removeDirectChildById(Tree *parent, int commentID)
{
    if (parent == NULL || parent->numChildren == 0)
        return false;

    for (int i = 0; i < parent->numChildren; ++i)
    {
        Tree *child = parent->children[i];
        if (child != NULL && child->data.commentId == commentID)
        {
            deleteSubTree(child);

            // shift remaining children left
            for (int j = i; j < parent->numChildren - 1; ++j)
                parent->children[j] = parent->children[j + 1];

            parent->numChildren--;
            if (parent->numChildren == 0)
            {
                free(parent->children);
                parent->children = NULL;
            }
            else
            {
                Tree **tmp = realloc(parent->children, parent->numChildren * sizeof(Tree *));
                if (tmp != NULL)
                    parent->children = tmp;
            }
            return true;
        }
    }

    return false;
}

// Search the tree for a parent whose direct child has commentID, then remove that child.
// Returns true if the child was found and removed.
static boolean findParentAndRemove(Tree *root, int commentID)
{
    if (root == NULL)
        return false;

    // iterative stack traversal to find a parent with a matching child
    Tree *stack[1024];
    int sp = 0;
    stack[sp++] = root;

    while (sp > 0)
    {
        Tree *cur = stack[--sp];
        if (cur == NULL)
            continue;

        // if any direct child matches, remove it
        if (removeDirectChildById(cur, commentID))
            return true;

        for (int i = 0; i < cur->numChildren; ++i)
            stack[sp++] = cur->children[i];
    }

    return false;
}

// Delete a comment id within a single tree. If the root matches, remove whole tree.
static boolean deleteCommentInTreeById(int cid, Tree **treePtr)
{
    if (treePtr == NULL || *treePtr == NULL)
        return false;
    Tree *root = *treePtr;
    if (root->data.commentId == cid)
    {
        deleteSubTree(root);
        *treePtr = NULL;
        return true;
    }
    if (findParentAndRemove(root, cid))
    {
        *treePtr = root;
        return true;
    }
    return false;
}

// list-of-tree wrapper: iterate trees and delete comment in each
void deleteCommentList(int commentID, List *commentTreeList)
{
    if (commentTreeList == NULL)
        return;
    List p = *commentTreeList;
    int idx = 0;

    while (p != NULL)
    {
        if (p->info.data_type == ENUM_TYPE_TREE_PTR)
        {
            Tree *t = p->info.Element.treePtr;

            if (t == NULL)
            {
                p = NEXT(p);
                idx++;
                continue;
            }

            // If root itself is the target, remove the entire tree and list node.
            if (t->data.commentId == commentID)
            {
                deleteSubTree(t);
                ElType out;
                deleteAt(commentTreeList, idx, &out);
                return;
            }

            // Otherwise search for a parent node within this tree and remove its child.
            if (findParentAndRemove(t, commentID))
            {
                // update pointer just in case (t remains valid)
                p->info.Element.treePtr = t;
                return;
            }
        }
        p = NEXT(p);
        idx++;
    }
}

// tree-level delete by postId (kept for reuse)
void deleteCommentsByPostId_tree(char *postID, Tree **commentTree)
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
        if (commentTree == NULL || *commentTree == NULL)
            continue;
        deleteCommentInTreeById(toDelete[i], commentTree);
    }
}

// list-of-tree wrapper: iterate trees and delete comments for postId
void deleteCommentsByPostId(char *postID, List *commentTreeList)
{
    if (commentTreeList == NULL || postID == NULL)
        return;
    List p = *commentTreeList;
    int idx = 0;
    while (p != NULL)
    {
        if (p->info.data_type == ENUM_TYPE_TREE_PTR && p->info.Element.treePtr != NULL)
        {
            Tree *t = p->info.Element.treePtr;
            deleteCommentsByPostId_tree(postID, &t);
            if (t == NULL)
            {
                ElType out;
                deleteAt(commentTreeList, idx, &out);
                p = *commentTreeList;
                idx = 0;
                continue;
            }
            else
            {
                p->info.Element.treePtr = t;
            }
        }
        p = NEXT(p);
        idx++;
    }
}

void addCommentReply(char *postID, int commentID, User creatorCredential, List *commentTreeList, PostList postList)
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
    commentIDNew = generateCommentID(commentTreeList, postID);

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
            addCommentList(commentNew, commentTreeList);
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
        else if (isUniqueCommentID(commentID, commentTreeList))
        {
            printf("Comment yang anda masukkan tidak ada!\n");
            printf("Silahkan masukkan comment ID yang valid\n");
        }
        else
        {
            // find the parent comment to ensure it exists and belongs to the same post
            // search across all trees
            Tree *stack[1024];
            int sp = 0;
            Tree *parentNode = NULL;
            List p = *commentTreeList;
            while (p != NULL && parentNode == NULL)
            {
                if (p->info.data_type == ENUM_TYPE_TREE_PTR && p->info.Element.treePtr != NULL)
                {
                    stack[sp++] = p->info.Element.treePtr;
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
                }
                p = NEXT(p);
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
                addCommentList(commentNew, commentTreeList);
                printf("Komentar berhasil ditambahkan ke post %s\n", parentComment.postId);
            }
        }
    }
}

void deleteCommentReply(char *postID, int commentID, User creatorCredential, List *commentTreeList, PostList postList)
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
        if (isUniqueCommentID(commentID, commentTreeList))
        {
            printf("Comment yang anda masukkan tidak ada!\n");
            printf("Silahkan masukkan comment ID yang valid\n");
        }
        else
        {
            // Verify that the requester is the author of the comment
            // search across all trees to find target comment and remember which
            // list node (tree) contains it so deletion is scoped to that tree.
            Tree *stack[1024];
            int sp = 0;
            Tree *targetNode = NULL;
            List p = *commentTreeList;
            List foundListNode = NULL;
            int foundIdx = -1;
            int searchIdx = 0;
            while (p != NULL && targetNode == NULL)
            {
                if (p->info.data_type == ENUM_TYPE_TREE_PTR && p->info.Element.treePtr != NULL)
                {
                    stack[sp++] = p->info.Element.treePtr;
                    while (sp > 0)
                    {
                        Tree *cur = stack[--sp];
                        if (cur->data.commentId == commentID && cur->data.postId != NULL && strcmp(cur->data.postId, postID) == 0)
                        {
                            targetNode = cur;
                            foundListNode = p;
                            foundIdx = searchIdx;
                            break;
                        }
                        for (int i = 0; i < cur->numChildren; ++i)
                            stack[sp++] = cur->children[i];
                    }
                }
                p = NEXT(p);
                searchIdx++;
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

            // Perform deletion only inside the tree that contained the target
            // comment. This avoids deleting a different tree that happens to
            // contain the same comment ID.
            if (foundListNode != NULL && foundIdx >= 0)
            {
                Tree *treePtr = foundListNode->info.Element.treePtr;
                deleteCommentInTreeById(commentID, &treePtr);
                if (treePtr == NULL)
                {
                    // locate the exact list node and delete it (avoid index mismatch)
                    List scan = *commentTreeList;
                    int delIdx = 0;
                    boolean deleted = false;
                    while (scan != NULL)
                    {
                        if (scan == foundListNode)
                        {
                            ElType out;
                            deleteAt(commentTreeList, delIdx, &out);
                            deleted = true;
                            break;
                        }
                        scan = NEXT(scan);
                        delIdx++;
                    }
                    if (!deleted)
                    {
                        // fallback: try deleting at recorded index if not found
                        if (foundIdx >= 0)
                        {
                            ElType out;
                            deleteAt(commentTreeList, foundIdx, &out);
                        }
                    }
                }
                else
                {
                    foundListNode->info.Element.treePtr = treePtr;
                }
            }
            else
            {
                // Fallback to global deletion if we couldn't determine the tree
                deleteCommentList(commentID, commentTreeList);
            }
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
    addCommentReply(postID, cid, DB_SESSION.LoggedUser, &DB_COMMENTS.commentTreeList, tmp);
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
    deleteCommentReply(postID, cid, DB_SESSION.LoggedUser, &DB_COMMENTS.commentTreeList, tmp);
}
