#ifndef ADTTREE_H
#define ADTTREE_H

/*
Tree akan terdiri dari data, yaitu nilai dari titik datanya (root),
kemudian numChildren, yaitu banyaknya anak dari root,
dan Children yang merupakan tree juga.
*/

#include "adt/adt-sederhana/comment.h"

typedef struct Tree
{
    Comment data; // Node menyimpan Comment sebagai data
    int numChildren;
    struct Tree **children;
} Tree;

Tree *createTree(char *c);
/*
Menkonstruksi sebuah Tree kosong (data kosong, numChildren = 0 dan Children = NULL)
*/

/**
 * @brief Buat Tree node dari objek Comment (deep-copy)
 */
Tree *createTreeFromComment(Comment c);

/**
 * @brief Ambil data Comment pada node (mengembalikan salinan/ by-value )
 */
Comment getTreeData(Tree *T);

/**
 * @brief Ganti data pada node, melakukan free pada isi lama lalu copy dari Comment baru
 */
void setTreeData(Tree *T, Comment c);

/**
 * @brief Jumlah anak dari node
 */
int getNumChildren(Tree *T);

/**
 * @brief Ambil child pada indeks (0-based), NULL jika indeks invalid
 */
Tree *getChild(Tree *T, int idx);

/**
 * @brief Predikat: apakah node adalah leaf (tidak punya anak)
 */
int isLeaf(Tree *T);

/**
 * @brief Predikat: apakah tree kosong (NULL)
 */
int isTreeEmpty(Tree *T);

/**
 * @brief Tambahkan child (dari Comment) ke parent langsung
 * @return pointer ke child yang baru ditambahkan
 */
Tree *addChildToTreeNode(Tree *parent, Comment child);

/**
 * @brief Tambahkan child (dari Comment) ke parent yang dicari berdasarkan konten (content)
 */
Tree *addChildByParentContent(Tree *T, char *parentContent, Comment child);

Tree *foundTree(Tree *T, char *p);
/*
Mencari lokasi Tree dengan parent p
*/

Tree *addChild(Tree *T, char *parent, char *newChild);
/*
Menambahkan child pada titik data tertentu.
*/

void printTree(Tree *T, int depth);
/*
Memprint Tree T, setiap indentasi ke dalam, dan ke bawah, merupakan 'child'nya
*/

void deleteSubTree(Tree *T);
/*
Prosedur untuk menghapus sub pohon T
*/

Tree *removeTree(Tree *T, char *target);
/*
Prosedur untuk menghapus subpohon T dengan titik data target
*/

int height(Tree *T);
/*
Menghitung kedalaman maksimum dari tree
*/

int numNode(Tree *T);
/*
Menghitung banyaknya node (parent) pada suatu pohon, atau banyaknya
titik data
*/

void printPrefix(Tree *T);
/*
Mengeluarkan output berupa urutan prefix
*/

Tree *loadTreeFromFile(const char *filename);
/*
Loading tree dari file berformat .txt.
Pada setiap baris, elemen pertamanya adalah parent
dan elemen - elemen berikutnya adalah child - childnya
Format:
root
Parent Child1 Child2 Child3 ...
...
*/

void saveTreeToFile(Tree *T, const char *filename);
/*
Menyimpan tree dengan format yang sama seperti loader.
*/

#endif