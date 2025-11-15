#include <stdio.h>
#include <stdlib.h>
#include "../../header/adt/adt-list-linier/listlinier.h"

Address newNode(ElType val)
{
    Address p = (Address) malloc(sizeof(Node));
    if (p != NULL) {
        INFO(p) = val;
        NEXT(p) = NULL;
    }
    return p;
}

void CreateList(List *l)
{
    *l = NULL;
}

boolean isEmpty(List l)
{
    return l == NULL;
}

ElType getElmt(List l, int idx)
{
    int i = 0;
    while (l != NULL && i < idx) {
        l = NEXT(l);
        i++;
    }
    return INFO(l);
}

void setElmt(List *l, int idx, ElType val)
{
    int i = 0;
    Address p = *l;
    while (p != NULL && i < idx) {
        p = NEXT(p);
        i++;
    }
    if (p != NULL) {
        INFO(p) = val;
    }
}

// int indexOf(List l, ElType val)
// {
//     int idx = 0;
//     while (l != NULL) {
//         if (isEqualElType(INFO(l),val)) {
//             return idx;
//         }
//         l = NEXT(l);
//         idx++;
//     }
//     return IDX_UNDEF;
// }

void insertFirst(List *l, ElType val)
{
    Address p = newNode(val);
    if (p != NULL) {
        NEXT(p) = *l;
        *l = p;
    }
}

void insertLast(List *l, ElType val)
{
    Address p = newNode(val);
    if (p != NULL) {
        if (isEmpty(*l)) {
            *l = p;
        } else {
            Address last = *l;
            while (NEXT(last) != NULL) {
                last = NEXT(last);
            }
            NEXT(last) = p;
        }
    }
}

void insertAt(List *l, ElType val, int idx)
{
    if (idx == 0) {
        insertFirst(l, val);
    } else {
        Address p = newNode(val);
        if (p != NULL) {
            Address prev = *l;
            int i = 0;
            while (prev != NULL && i < idx - 1) {
                prev = NEXT(prev);
                i++;
            }
            if (prev != NULL) {
                NEXT(p) = NEXT(prev);
                NEXT(prev) = p;
            }
        }
    }
}

void deleteFirst(List *l, ElType *val)
{
    Address p = *l;
    *val = INFO(p);
    *l = NEXT(p);
    free(p);
}

void deleteLast(List *l, ElType *val)
{
    Address p = *l;
    if (NEXT(p) == NULL) {
        *val = INFO(p);
        *l = NULL;
        free(p);
    } else {
        Address prev = NULL;
        while (NEXT(p) != NULL) {
            prev = p;
            p = NEXT(p);
        }
        *val = INFO(p);
        NEXT(prev) = NULL;
        free(p);
    }
}

void deleteAt(List *l, int idx, ElType *val)
{
    if (idx == 0) {
        deleteFirst(l, val);
    } else {
        Address prev = *l;
        int i = 0;
        while (prev != NULL && i < idx - 1) {
            prev = NEXT(prev);
            i++;
        }
        if (prev != NULL && NEXT(prev) != NULL) {
            Address del = NEXT(prev);
            *val = INFO(del);
            NEXT(prev) = NEXT(del);
            free(del);
        }
    }
}

void displayList(List l)
{
    printf("[");
    while (l != NULL) {
        printf("%d", INFO(l));
        if (NEXT(l) != NULL) {
            printf(",");
        }
        l = NEXT(l);
    }
    printf("]\n");
}

int length(List l)
{
    int count = 0;
    while (l != NULL) {
        count++;
        l = NEXT(l);
    }
    return count;
}

List concat(List l1, List l2)
{
    List l3;
    CreateList(&l3);
    Address p = l1;
    while (p != NULL) {
        insertLast(&l3, INFO(p));
        p = NEXT(p);
    }
    p = l2;
    while (p != NULL) {
        insertLast(&l3, INFO(p));
        p = NEXT(p);
    }
    return l3;
}

// boolean isEqualPost (Post p1, Post p2){
//     return (p1.post_id == p2.post_id);
// }

// boolean isEqualComment (Comment p1, Comment p2){
//     return (p1.comment_id == p2.comment_id);
// }

// boolean isEqualSocial (Social p1, Social p2){
//     return (p1.);
// }

// boolean isEqualUser (User p1, User p2){
//     return false;
// }

// boolean isEqualVote (Vote p1, Vote p2){
//     return false;
// }

// boolean isEqualInt (int p1, int p2){
//     return false;
// }

// boolean isEqualString (char* w1, char* w2){
//     int idx = 0;
//     if (w1[idx] != '\0')
// }

// boolean isEqualElType (ElType x1, ElType x2){
//     if (x1.data_type == x2.data_type){
//         if (x1.data_type = ENUM_TYPE_POST){
            
//         }
//     }else return false;
// }