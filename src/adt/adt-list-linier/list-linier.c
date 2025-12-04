#include <stdio.h>
#include <stdlib.h>
#include "adt/adt-list-linier/list-linier.h"

Address newNode(ElType val)
{
    Address p = (Address)malloc(sizeof(Node));
    if (p != NULL)
    {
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
    ElType cannotGet;
    cannotGet.data_type = 6;
    cannotGet.Element.num = 0;

    if (idx < 0){
        printf("Error: indeks tidak boleh negatif, output yang diberikan berupa tipe data num dengan konten 0.");
        return cannotGet;

    } 

    if (length(l) == 0){
        printf("Error: List kosong, output yang diberikan berupa tipe data num dengan konten 0.");
        return cannotGet;
    }

    int i = 0;
    while (l != NULL && i < idx)
    {
        l = NEXT(l);
        i++;
    }
    return INFO(l);
}

void setElmt(List *l, int idx, ElType val)
{
    int i = 0;
    Address p = *l;
    while (p != NULL && i < idx)
    {
        p = NEXT(p);
        i++;
    }
    if (p != NULL)
    {
        INFO(p) = val;
    }
}

void insertFirst(List *l, ElType val)
{
    Address p = newNode(copyEltype(val));
    if (p != NULL)
    {
        NEXT(p) = *l;
        *l = p;
    }
}

void insertLast(List *l, ElType val)
{
    Address p = newNode(copyEltype(val));
    if (p != NULL)
    {
        if (isEmpty(*l))
        {
            *l = p;
        }
        else
        {
            Address last = *l;
            while (NEXT(last) != NULL)
            {
                last = NEXT(last);
            }
            NEXT(last) = p;
        }
    }
}

void insertAt(List *l, ElType val, int idx)
{
    if (idx < 0){
        printf("Error: indeks tidak boleh negatif !\n");
        return;
    } 
    if (idx == 0)
    {
        insertFirst(l, val);
    }
    else
    {
        Address p = newNode(copyEltype(val));
        if (p != NULL)
        {
            Address prev = *l;
            int i = 0;
            while (prev != NULL && i < idx - 1)
            {
                prev = NEXT(prev);
                i++;
            }
            if (prev != NULL)
            {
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
    if (NEXT(p) == NULL)
    {
        *val = INFO(p);
        *l = NULL;
        free(p);
    }
    else
    {
        Address prev = NULL;
        while (NEXT(p) != NULL)
        {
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
    if (idx == 0)
    {
        deleteFirst(l, val);
    }
    else
    {
        Address prev = *l;
        int i = 0;
        while (prev != NULL && i < idx - 1)
        {
            prev = NEXT(prev);
            i++;
        }
        if (prev != NULL && NEXT(prev) != NULL)
        {
            Address del = NEXT(prev);
            *val = INFO(del);
            NEXT(prev) = NEXT(del);
            free(del);
        }
    }
}

void displayEltype(ElType element)
{
    switch (element.data_type)
    {
    case ENUM_TYPE_POST:
        displayPost(element.Element.post);
        break;

    case ENUM_TYPE_COMMENT:
        displayComment(element.Element.comment);
        break;

    case ENUM_TYPE_USER:
        displayUser(element.Element.user);
        break;

    case ENUM_TYPE_VOTE:
        displayVote(element.Element.vote);
        break;

    case ENUM_TYPE_SOCIAL:
        displaySocial(element.Element.social);
        break;

    case ENUM_TYPE_SUBGRODDIT:
        displaySubgroddit(element.Element.subgroddit);
        break;

    case ENUM_TYPE_INT:
        printf("%d", element.Element.num);
        break;

    case ENUM_TYPE_TREE_PTR:
        printTreeOfComment(element.Element.treePtr, 0);
        break;

    default:
        break;
    }
}

void displayList(List l)
{
    printf("[");
    while (l != NULL)
    {
        displayEltype(INFO(l));
        if (NEXT(l) != NULL)
        {
            printf(",");
        }
        l = NEXT(l);
    }
    printf("]\n");
}

int length(List l)
{
    int count = 0;
    while (l != NULL)
    {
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
    while (p != NULL)
    {
        insertLast(&l3, INFO(p));
        p = NEXT(p);
    }
    p = l2;
    while (p != NULL)
    {
        insertLast(&l3, INFO(p));
        p = NEXT(p);
    }
    return l3;
}

boolean isEqualInt(int p1, int p2)
{
    return (p1 == p2);
}

boolean isEqualString(char *w1, char *w2)
{
    int idx = 0;
    while (w1[idx] != '\0' && w2[idx] != '\0')
    {
        if (w1[idx] != w2[idx])
        {
            return false;
        }
        idx++;
    }
    if (w1[idx] != w2[idx])
    {
        return false;
    }
    return true;
}

boolean isEqualPost(Post p1, Post p2)
{
    return isEqualString(p1.postId, p2.postId);
}

boolean isEqualComment(Comment p1, Comment p2)
{
    return isEqualInt(p1.commentId, p2.commentId);
}

boolean isEqualSocial(Social p1, Social p2)
{
    return isEqualString(p1.followingId, p2.followingId) && isEqualString(p1.followerId, p2.followerId);
}

boolean isEqualUser(User p1, User p2)
{
    return isEqualString(p1.userId, p2.userId);
}

boolean isEqualVote(Vote p1, Vote p2)
{
    return isEqualString(p1.userId, p2.userId) && isEqualString(p1.voteType, p2.voteType) && isEqualString(p1.targetId, p2.targetId) && isEqualString(p1.targetType, p2.targetType);
}

boolean isEqualSubgroddit(Subgroddit p1, Subgroddit p2)
{
    return isEqualString(p1.subgrodditId, p2.subgrodditId);
}

boolean isSamePointerTree(Tree *tPtr1, Tree *tPtr2){
    return tPtr1 == tPtr2;
}

boolean isSameContentTree(Tree *tPtr1, Tree *tPtr2){
    if (tPtr1 == NULL && tPtr2 == NULL) return true;
    if (tPtr1 == NULL || tPtr2 == NULL) return false;

    if (isEqualComment(tPtr1->data, tPtr2->data)){
        if (tPtr1->numChildren == tPtr2->numChildren){
            for (int i = 0; i < tPtr1->numChildren; i++){
                if(!isSameContentTree(tPtr1->children[i],tPtr2->children[i])) return false;
            }
            return true;
        }else return false;
    }else return false;
}

boolean isEqualElType(ElType x1, ElType x2)
{
    if (x1.data_type == x2.data_type)
    {
        switch (x1.data_type)
        {
        case ENUM_TYPE_POST:
            return isEqualPost(x1.Element.post, x2.Element.post);
            break;

        case ENUM_TYPE_COMMENT:
            return isEqualComment(x1.Element.comment, x2.Element.comment);
            break;

        case ENUM_TYPE_USER:
            return isEqualUser(x1.Element.user, x2.Element.user);
            break;

        case ENUM_TYPE_VOTE:
            return isEqualVote(x1.Element.vote, x2.Element.vote);
            break;

        case ENUM_TYPE_SOCIAL:
            return isEqualSocial(x1.Element.social, x2.Element.social);
            break;

        case ENUM_TYPE_SUBGRODDIT:
            return isEqualSubgroddit(x1.Element.subgroddit, x2.Element.subgroddit);
            break;

        case ENUM_TYPE_INT:
            return isEqualInt(x1.Element.num, x2.Element.num);
            break;
        
        case ENUM_TYPE_TREE_PTR:
            return isSameContentTree(x1.Element.treePtr, x2.Element.treePtr);
            break;

        default:
            return false;
        }
    }
    else
        return false;
}

int indexOf(List l, ElType val)
{
    int idx = 0;
    while (l != NULL)
    {
        if (isEqualElType(INFO(l), val))
        {
            return idx;
        }
        l = NEXT(l);
        idx++;
    }
    return IDX_UNDEF;
}

ElType copyEltype (ElType src){
    ElType dest, cannotCopy;
    cannotCopy.data_type = 6;
    cannotCopy.Element.num = 0;

    switch (src.data_type)
    {
    case ENUM_TYPE_POST:
        dest.data_type = ENUM_TYPE_POST;
        dest.Element.post = makePost(src.Element.post.postId,src.Element.post.subgrodditId, src.Element.post.authorId, src.Element.post.title, src.Element.post.content,src.Element.post.createdAt,src.Element.post.upvotes, src.Element.post.downvotes);
        break;

    case ENUM_TYPE_COMMENT:
        dest.data_type = ENUM_TYPE_COMMENT;
        dest.Element.comment = makeComment(src.Element.comment.commentId,src.Element.comment.postId, src.Element.comment.authorId, src.Element.comment.parentCommentId, src.Element.comment.content,src.Element.comment.upvotes, src.Element.comment.downvotes);
        break;

    case ENUM_TYPE_USER:
        dest.data_type = ENUM_TYPE_USER;
        dest.Element.user = makeuser(src.Element.user.userId, src.Element.user.username, src.Element.user.password, src.Element.user.karma, src.Element.user.createdAt);
        break;

    case ENUM_TYPE_VOTE:
        dest.data_type = ENUM_TYPE_VOTE;
        dest.Element.vote = makeVote(src.Element.vote.userId,src.Element.vote.targetType, src.Element.vote.targetId, src.Element.vote.voteType);
        break;

    case ENUM_TYPE_SOCIAL:
        dest.data_type = ENUM_TYPE_SOCIAL;
        dest.Element.social = makeSocial(src.Element.social.followerId,src.Element.social.followerId);
        break;

    case ENUM_TYPE_SUBGRODDIT:
        dest.data_type = ENUM_TYPE_SUBGRODDIT;
        dest.Element.subgroddit = makeSubgroddit(src.Element.subgroddit.subgrodditId,src.Element.subgroddit.name);
        break;

    case ENUM_TYPE_INT:
        dest.data_type = ENUM_TYPE_INT;
        dest.Element.num = src.Element.num;
        break;

    case ENUM_TYPE_TREE_PTR:
        dest.data_type = ENUM_TYPE_TREE_PTR;
        dest.Element.treePtr = src.Element.treePtr;
        break;

    default:
        return cannotCopy;
    }

    return dest;
}

void printTreeOfComment(Tree *tree, int depth){
    if (tree == NULL) return;
    for (int i = 0; i < depth; i++){
        printf("\t");
    }
    printf("Post_id:%s - Parrent_C_id:%d - Comment_id:%d\n",  tree->data.postId, tree->data.parentCommentId, tree->data.commentId);
    if (tree->numChildren != 0){
        depth++;
        for (int i = 0; i < tree->numChildren; i++){
            printTreeOfComment(tree->children[i], depth);
        }
    }
}