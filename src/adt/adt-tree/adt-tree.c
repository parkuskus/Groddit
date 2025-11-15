#include <stdio.h>
#include <stdlib.h>
#include "../../header/adt/adt-tree/adt-tree.h"
#include <string.h>
Tree *createTree(char c)
{
    Tree *T = (Tree *)malloc(sizeof(Tree));
    T->data = c;
    T->numChildren = 0;
    T->children = NULL;
    return T;
}

Tree *foundTree(Tree *T, char p)
{
    if (T == NULL)
        return NULL;
    if (T->data == p)
    {
        return T;
    }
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

Tree *addChild(Tree *T, char parent, char newChild)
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

void deleteSubTree(Tree *T)
{
    if (T == NULL)
        return;
    for (int i = 0; i < T->numChildren; i++)
    {
        deleteSubTree(T->children[i]);
    }
    free(T->children);
    free(T);
}

Tree *removeTree(Tree *T, char target)
{
    if (T == NULL)
        return NULL;

    if (T->data == target)
    {
        deleteSubTree(T);
        return NULL;
    }
    for (int i = 0; i < T->numChildren; i++)
    {
        Tree *child = T->children[i];
        if (child->data == target)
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

    printf("%c\n", T->data);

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
    printf("%c ", T->data);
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

    char rootChar = line[0];
    Tree *root = createTree(rootChar);

    // Buffer untuk parent dan children
    while (fgets(line, sizeof(line), f))
    {
        if (line[0] == '\n' || line[0] == '\0')
            continue;

        char *token = strtok(line, " \n");
        char parent = token[0];

        Tree *parentNode = foundTree(root, parent);
        if (!parentNode)
            continue;

        while ((token = strtok(NULL, " \n")) != NULL)
        {
            char child = token[0];
            addChild(root, parent, child);
        }
    }
    fclose(f);
    return root;
}

void saveNode(FILE *f, Tree *T)
{
    if (T == NULL)
        return;

    fprintf(f, "%c", T->data);

    for (int i = 0; i < T->numChildren; i++)
    {
        fprintf(f, " %c", T->children[i]->data);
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
    fprintf(f, "%c\n", T->data);

    // Tulis subtree
    for (int i = 0; i < T->numChildren; i++)
    {
        saveNode(f, T->children[i]);
    }

    fclose(f);
}
