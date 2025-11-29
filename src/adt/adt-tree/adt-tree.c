#include <stdio.h>
#include <stdlib.h>
#include "adt/adt-tree/adt-tree.h"
#include <string.h>
#include "header/utils/mesin/mesinkata.h"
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

    char line[512];

    // Read first non-empty line and parse root label using mesin kata (string input)
    while (fgets(line, sizeof(line), f))
    {
        // skip lines that are all whitespace
        int k = 0;
        while (line[k] && (line[k] == ' ' || line[k] == '\t' || line[k] == '\r' || line[k] == '\n'))
            k++;
        if (line[k] == '\0')
            continue;

        // tokenize the line as a string input to mesinkata
        STARTWORD(STRING_INPUT, line, NULL);
        if (EndWord)
        {
            fclose(f);
            return NULL;
        }

        char rootStr[256];
        int len = currentWord.Length;
        if (len >= (int)sizeof(rootStr))
            len = sizeof(rootStr) - 1;
        memcpy(rootStr, currentWord.TabWord, len);
        rootStr[len] = '\0';

        Tree *root = createTree(rootStr);

        // Now parse remaining lines: each line => parent followed by children
        while (fgets(line, sizeof(line), f))
        {
            int m = 0;
            while (line[m] && (line[m] == ' ' || line[m] == '\t' || line[m] == '\r' || line[m] == '\n'))
                m++;
            if (line[m] == '\0')
                continue;

            STARTWORD(STRING_INPUT, line, NULL);
            if (EndWord)
                continue;

            char parentStr[256];
            int plen = currentWord.Length;
            if (plen >= (int)sizeof(parentStr))
                plen = sizeof(parentStr) - 1;
            memcpy(parentStr, currentWord.TabWord, plen);
            parentStr[plen] = '\0';

            // read child tokens until EndWord
            while (!EndWord)
            {
                ADVWORD();
                if (EndWord)
                    break;
                char childStr[256];
                int clen = currentWord.Length;
                if (clen >= (int)sizeof(childStr))
                    clen = sizeof(childStr) - 1;
                memcpy(childStr, currentWord.TabWord, clen);
                childStr[clen] = '\0';
                addChild(root, parentStr, childStr);
            }
        }

        fclose(f);
        return root;
    }

    fclose(f);
    return NULL;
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
