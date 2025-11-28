#include <stdio.h>
#include <stdlib.h>
#include "header/adt/adt-tree/adt-tree.h"
#include <string.h>
// createTree keeps API compatible: accepts a string label and constructs a Comment
Tree *createTree(char *c)
{
    Tree *T = (Tree *)malloc(sizeof(Tree));
    // create a Comment with content = c; other fields are default/empty
    T->data = makeComment(0, "", "", -1, c, 0, 0);

    T->numChildren = 0;
    T->children = NULL;
    return T;
}

Tree *foundTree(Tree *T, char *p)
{
    if (T == NULL)
        return NULL;
    if (strcmp(T->data.content, p) == 0)
        return T;
    for (int i = 0; i < T->numChildren; i++)
    {
        Tree *found = foundTree(T->children[i], p);
        if (found != NULL)
        {
            return found;
        }
    }
    return NULL;
}

Tree *addChild(Tree *T, char *parent, char *newChild)
{
    if (T == NULL)
        return NULL;

    Tree *parentTree = foundTree(T, parent);
    if (parentTree == NULL)
        return T;
    Tree *childTree = createTree(newChild);
    int newSize = parentTree->numChildren + 1;
    parentTree->children = realloc(parentTree->children, newSize * sizeof(Tree *));
    parentTree->children[newSize - 1] = childTree;
    parentTree->numChildren++;

    return T;
}

/* New APIs: constructors/selectors/predicates for Comment-backed Tree */
Tree *createTreeFromComment(Comment c)
{
    Tree *T = (Tree *)malloc(sizeof(Tree));
    // deep-copy comment into node
    T->data = makeComment(c.commentId, c.postId, c.authorId, c.parentCommentId, c.content, c.upvotes, c.downvotes);
    T->numChildren = 0;
    T->children = NULL;
    return T;
}

Comment getTreeData(Tree *T)
{
    if (T == NULL)
    {
        Comment empty = makeComment(0, "", "", -1, "", 0, 0);
        return empty;
    }
    return T->data;
}

void setTreeData(Tree *T, Comment c)
{
    if (T == NULL)
        return;
    freeComment(&T->data);
    T->data = makeComment(c.commentId, c.postId, c.authorId, c.parentCommentId, c.content, c.upvotes, c.downvotes);
}

int getNumChildren(Tree *T)
{
    if (T == NULL)
        return 0;
    return T->numChildren;
}

Tree *getChild(Tree *T, int idx)
{
    if (T == NULL)
        return NULL;
    if (idx < 0 || idx >= T->numChildren)
        return NULL;
    return T->children[idx];
}

int isLeaf(Tree *T)
{
    if (T == NULL)
        return 1;
    return T->numChildren == 0;
}

int isTreeEmpty(Tree *T)
{
    return T == NULL;
}

Tree *addChildToTreeNode(Tree *parent, Comment child)
{
    if (parent == NULL)
        return NULL;
    Tree *childTree = createTreeFromComment(child);
    int newSize = parent->numChildren + 1;
    parent->children = realloc(parent->children, newSize * sizeof(Tree *));
    parent->children[newSize - 1] = childTree;
    parent->numChildren++;
    return childTree;
}

Tree *addChildByParentContent(Tree *T, char *parentContent, Comment child)
{
    Tree *parentTree = foundTree(T, parentContent);
    if (parentTree == NULL)
        return T;
    addChildToTreeNode(parentTree, child);
    return T;
}

void deleteSubTree(Tree *T)
{
    if (T == NULL)
        return;
    for (int i = 0; i < T->numChildren; i++)
    {
        deleteSubTree(T->children[i]);
    }
    // free comment internals
    freeComment(&T->data);
    free(T->children);
    free(T);
}

Tree *removeTree(Tree *T, char *target)
{
    if (T == NULL)
        return NULL;

        if (strcmp(T->data.content, target) == 0)
    {
        deleteSubTree(T);
        return NULL;
    }
    for (int i = 0; i < T->numChildren; i++)
    {
        Tree *child = T->children[i];
        if (strcmp(child->data.content, target) == 0)
        {
            deleteSubTree(child);

            for (int j = i; j < T->numChildren - 1; j++)
            {
                T->children[j] = T->children[j + 1];
            }
            T->numChildren--;
            if (T->numChildren == 0)
            {
                free(T->children);
                T->children = NULL;
            }
            else
            {
                T->children = realloc(T->children, T->numChildren * sizeof(Tree *));
            }
            return T;
        }
        Tree *lebihDalam = removeTree(child, target);
        if (lebihDalam == NULL)
            return T;
    }
    return T;
}

void printTree(Tree *T, int depth)
{
    if (T == NULL)
        return;

    for (int i = 0; i < depth; i++)
    {
        printf("  ");
    }

    printf("%s\n", T->data.content);

    for (int i = 0; i < T->numChildren; i++)
    {
        printTree(T->children[i], depth + 1);
    }
}

int height(Tree *T)
{
    if (T == NULL)
        return 0;
    int max = 0;
    for (int i = 0; i < T->numChildren; i++)
    {
        int h = height(T->children[i]);
        if (h > max)
            max = h;
    }
    return max + 1;
}
int numNode(Tree *T)
{
    int count = 1;
    if (T == NULL)
        return 0;
    for (int i = 0; i < T->numChildren; i++)
    {
        count += numNode(T->children[i]);
    }
    return count;
}
void printPrefix(Tree *T)
{
    if (T == NULL)
        return;
    printf("%s\n", T->data.content);
    for (int i = 0; i < T->numChildren; i++)
    {
        printPrefix(T->children[i]);
    }
}

Tree *loadTreeFromFile(const char *filename)
{
    FILE *f = fopen(filename, "r");
    if (!f)
    {
        printf("Error: file tidak ditemukan!\n");
        return NULL;
    }

    char line[256];

    // Baris pertama = root
    if (!fgets(line, sizeof(line), f))
    {
        fclose(f);
        return NULL;
    }

    char rootStr[256];
    sscanf(line, "%s", rootStr);
    Tree *root = createTree(rootStr);

    // Buffer untuk parent dan children
    while (fgets(line, sizeof(line), f))
    {
        if (line[0] == '\n' || line[0] == '\0')
            continue;

        char *token = strtok(line, " \n");
        if (!token)
            continue;
        char parentStr[256];
        strcpy(parentStr, token);

        /// Tree *parentNode = foundTree(root, parentStr);
        if (!parentStr)
            continue;

        while ((token = strtok(NULL, " \n")) != NULL)
        {
            char childStr[256];
            strcpy(childStr, token);
            addChild(root, parentStr, childStr);
        }
    }
    fclose(f);
    return root;
}

void saveNode(FILE *f, Tree *T)
{
    if (T == NULL)
        return;

    fprintf(f, "%s", T->data.content);

    for (int i = 0; i < T->numChildren; i++)
    {
        fprintf(f, " %s", T->children[i]->data.content);
    }
    fprintf(f, "\n");

    for (int i = 0; i < T->numChildren; i++)
    {
        saveNode(f, T->children[i]);
    }
}

void saveTreeToFile(Tree *T, const char *filename)
{
    FILE *f = fopen(filename, "w");
    if (!f)
    {
        printf("Error: tidak dapat menulis file!\n");
        return;
    }

    // Tulis root dulu
    fprintf(f, "%s\n", T->data.content);

    // Tulis subtree
    for (int i = 0; i < T->numChildren; i++)
    {
        saveNode(f, T->children[i]);
    }

    fclose(f);
}
