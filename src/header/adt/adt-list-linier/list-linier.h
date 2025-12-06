/* File : listlinier.h */
/* contoh ADT list berkait dengan representasi fisik pointer  */
/* Representasi address dengan pointer */
/* ElType adalah integer */

#ifndef LISTLINIER_H
#define LISTLINIER_H

#include "boolean.h"
#include "adt/adt-sederhana/adt-sederhana.h"
#include "adt/adt-tree/adt-tree.h"

/* Definisi Node : */

#define ENUM_TYPE_POST 0
#define ENUM_TYPE_COMMENT 1
#define ENUM_TYPE_SOCIAL 2
#define ENUM_TYPE_SUBGRODDIT 3
#define ENUM_TYPE_USER 4
#define ENUM_TYPE_VOTE 5
#define ENUM_TYPE_INT 6
#define ENUM_TYPE_TREE_PTR 7

typedef struct Eltype
{
    int data_type;
    union
    {
        Post post;
        Comment comment;
        Social social;
        Subgroddit subgroddit;
        User user;
        Vote vote;
        int num;
        Tree *treePtr;
    } Element;
} ElType;

typedef struct node *Address;
typedef struct node
{
    ElType info;
    Address next;
} Node;

#define INFO(p) (p)->info
#define NEXT(p) (p)->next

Address newNode(ElType val);

/* Definisi List : */
/* List kosong : FIRST(l) = NULL */
/* Setiap elemen dengan Address p dapat diacu INFO(p), NEXT(p) */
/* Elemen terakhir list: jika addressnya Last, maka NEXT(Last)=NULL */

typedef Address List;

#define IDX_UNDEF (-1)
#define FIRST(l) (l)

//=== Tipe Bentukan Dengan Elemen ADT Sederhana ===
/**
 * List ini menjadi tipe data bentukan yang
 * menyimpan daftar komentar selama program berjalan.
 */
typedef struct CommentList
{
    List commentList;
} CommentList;

typedef struct PostList
{
    List postList;
} PostList;

typedef struct SocialList
{
    List socialList;
} SocialList;

typedef struct SubgrodditList
{
    List subgrodditList;
} SubgrodditList;

typedef struct UserList
{
    List userList;
} UserList;

typedef struct VoteList
{
    List vote_list;
} VoteList;

/* PROTOTYPE */
/****************** PEMBUATAN LIST KOSONG ******************/
void CreateList(List *l);
/* I.S. sembarang             */
/* F.S. Terbentuk list kosong */

/****************** TEST LIST KOSONG ******************/
boolean isEmpty(List l);
/* Mengirim true jika list kosong */

/****************** GETTER SETTER ******************/
ElType getElmt(List l, int idx);
/* I.S. l terdefinisi, idx indeks yang valid dalam l, yaitu 0..length(l) */
/* F.S. Mengembalikan nilai elemen l pada indeks idx */

void setElmt(List *l, int idx, ElType val);
/* I.S. l terdefinisi, idx indeks yang valid dalam l, yaitu 0..length(l) */
/* F.S. Mengubah elemen l pada indeks ke-idx menjadi val */

int indexOf(List l, ElType val);
/* I.S. l, val terdefinisi */
/* F.S. Mencari apakah ada elemen list l yang bernilai val */
/* Jika ada, mengembalikan indeks elemen pertama l yang bernilai val */
/* Mengembalikan IDX_UNDEF jika tidak ditemukan */

/****************** PRIMITIF BERDASARKAN NILAI ******************/
/*** PENAMBAHAN ELEMEN ***/
void insertFirst(List *l, ElType val);
/* I.S. l mungkin kosong */
/* F.S. Melakukan alokasi sebuah elemen dan */
/* menambahkan elemen pertama dengan nilai val jika alokasi berhasil. */
/* Jika alokasi gagal: I.S.= F.S. */

void insertLast(List *l, ElType val);
/* I.S. l mungkin kosong */
/* F.S. Melakukan alokasi sebuah elemen dan */
/* menambahkan elemen list di akhir: elemen terakhir yang baru */
/* bernilai val jika alokasi berhasil. Jika alokasi gagal: I.S.= F.S. */

void insertAt(List *l, ElType val, int idx);
/* I.S. l tidak mungkin kosong, idx indeks yang valid dalam l, yaitu 0..length(l) */
/* F.S. Melakukan alokasi sebuah elemen dan */
/* menyisipkan elemen dalam list pada indeks ke-idx (bukan menimpa elemen di i) */
/* yang bernilai val jika alokasi berhasil. Jika alokasi gagal: I.S.= F.S. */

/*** PENGHAPUSAN ELEMEN ***/
void deleteFirst(List *l, ElType *val);
/* I.S. List l tidak kosong  */
/* F.S. Elemen pertama list dihapus: nilai info disimpan pada x */
/*      dan alamat elemen pertama di-dealokasi */
void deleteLast(List *l, ElType *val);
/* I.S. list tidak kosong */
/* F.S. Elemen terakhir list dihapus: nilai info disimpan pada x */
/*      dan alamat elemen terakhir di-dealokasi */

void deleteAt(List *l, int idx, ElType *val);
/* I.S. list tidak kosong, idx indeks yang valid dalam l, yaitu 0..length(l) */
/* F.S. val diset dengan elemen l pada indeks ke-idx. */
/*      Elemen l pada indeks ke-idx dihapus dari l */

/****************** PROSES SEMUA ELEMEN LIST ******************/
void displayEltype(ElType element);
//Fungsi bantu untuk displayList

void displayList(List l);
// void printInfo(List l);
/* I.S. List mungkin kosong */
/* F.S. Jika list tidak kosong, iai list dicetak ke kanan: [e1,e2,...,en] */
/* Contoh : jika ada tiga elemen bernilai 1, 20, 30 akan dicetak: [1,20,30] */
/* Jika list kosong : menulis [] */
/* Tidak ada tambahan karakter apa pun di awal, akhir, atau di tengah */

int length(List l);
/* Mengirimkan banyaknya elemen list; mengirimkan 0 jika list kosong */

/****************** PROSES TERHADAP LIST ******************/
List concat(List l1, List l2);
/* I.S. l1 dan l2 sembarang */
/* F.S. l1 dan l2 kosong, l3 adalah hasil konkatenasi l1 & l2 */
/* Konkatenasi dua buah list : l1 dan l2    */
/* menghasilkan l3 yang baru (dengan elemen list l1 dan l2 secara beurutan). */
/* Tidak ada alokasi/dealokasi pada prosedur ini */

/***************  FUNGSI BANTU MENCARI INDEX  ******************/
boolean isEqualInt(int p1, int p2);
boolean isEqualString(char *w1, char *w2);
boolean isEqualPost(Post p1, Post p2);
boolean isEqualComment(Comment p1, Comment p2);
boolean isEqualSocial(Social p1, Social p2);
boolean isEqualUser(User p1, User p2);
boolean isEqualVote(Vote p1, Vote p2);
boolean isEqualSubgroddit(Subgroddit p1, Subgroddit p2);
boolean isSamePointerTree(Tree *tPtr1, Tree *tPtr2);
boolean isSameContentTree(Tree *tPtr1, Tree *tPtr2);
boolean isEqualElType(ElType x1, ElType x2);

/***************  FUNGSI BANTU INSERT  ******************/
ElType copyEltype(ElType src);

/****** FUNGSI BANTU MENAMPILKAN TREE OF COMMENT ********/
void printTreeOfComment(Tree *tree, int depth);

#endif