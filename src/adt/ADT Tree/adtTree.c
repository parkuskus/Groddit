#include <stdio.h>
#include <stdlib.h>
#include "../../header/adtTree.h"

Tree* createTree(char c){
    Tree *T=(Tree*)malloc(sizeof(Tree));
    T->data=c;
    T->numChildren=0;
    T->Children=NULL;
    return T;
}

Tree* foundTree(Tree *T,char p){
    if(T==NULL) return NULL;
    if(T->data == p){
        return T;
    }
    for(int i = 0 ; i < T->numChildren ; i ++){
        Tree* found = foundTree(T->Children[i],p);
        if(found!=NULL){
            return found;
        }
    }
    return NULL;

}    

Tree* addChild(Tree *T, char parent, char newChild){
    if(T==NULL) return NULL;

    Tree* parentTree=foundTree(T,parent);
    if(parentTree==NULL) return T;

    Tree* childTree=createTree(newChild);
    int newSize = parentTree->numChildren + 1;
    parentTree->Children=realloc(parentTree->Children,newSize*sizeof(Tree*));
    parentTree->Children[newSize-1]=childTree;
    parentTree->numChildren++;

    return T;
}

void deleteSubTree(Tree*T){
    if(T==NULL) return;
    for(int i = 0 ; i < T->numChildren ; i++){
        deleteSubTree(T->Children[i]);
    }
    free(T->Children);
    free(T);
}


Tree* removeTree(Tree *T, char target){
    if(T==NULL) return NULL;

    if(T->data == target){
        deleteSubTree(T);
        return NULL;
    }
    for(int i = 0 ; i < T->numChildren ; i++){
        Tree *child=T->Children[i];
        if(child->data == target){
            deleteSubTree(child);

            for(int j = i ; j < T->numChildren-1;j++){
                T->Children[j]=T->Children[j+1];
            }
            T->numChildren--;
            if (T->numChildren == 0) {
                free(T->Children);
                T->Children = NULL;
            } else {
                T->Children = realloc(T->Children, T->numChildren * sizeof(Tree*));
            }
            return T;
        }
        Tree* lebihDalam = removeTree(child,target);
        if(lebihDalam == NULL) return T;
    }
    return T;
}

void printTree(Tree* T, int depth) {
    if (T == NULL) return;

    for (int i = 0; i < depth; i++) {
        printf("  "); 
    }

    
    printf("%c\n", T->data);

    for (int i = 0; i < T->numChildren; i++) {
        printTree(T->Children[i], depth + 1);
    }
}

int height(Tree *T){
    if(T==NULL) return 0;
    int max = 0 ;
    for(int i = 0 ; i < T->numChildren ; i ++){
        int h = height(T->Children[i]);
        if(h > max ) max = h ;
    }
    return max + 1;
}
int numNode(Tree*T){
    int count = 1 ;
    if(T==NULL) return 0;
    for(int i = 0 ; i < T->numChildren ; i++){
        count+=numNode(T->Children[i]);
    }
    return count;
}
void printPrefix(Tree* T) {
    if (T == NULL) return;
    printf("%c ",T->data);
    for(int i = 0 ; i < T->numChildren ; i++){
        printPrefix(T->Children[i]);
    }
}