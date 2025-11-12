#ifndef ADTTREE_H
#define ADTTREE_H

/*
Tree akan terdiri dari data, yaitu nilai dari titik datanya (root),
kemudian numChildren, yaitu banyaknya anak dari root,
dan Children yang merupakan tree juga.
*/

typedef struct Tree{
    char data; // Untuk sekarang, digunakan char
    int numChildren;
    struct Tree **Children;
}Tree;

Tree* createTree(char c);
/*
Menkonstruksi sebuah Tree kosong (data kosong, numChildren = 0 dan Children = NULL)
*/

Tree* foundTree(Tree *T,char p);
/*
Mencari lokasi Tree dengan parent p
*/

Tree* addChild(Tree *T, char parent, char newChild);
/*
Menambahkan child pada titik data tertentu. 
*/

void printTree(Tree* T, int depth);
/*
Memprint Tree T, setiap indentasi ke dalam, dan ke bawah, merupakan 'child'nya
*/

void deleteSubTree(Tree*T);
/*
Prosedur untuk menghapus sub pohon T
*/

Tree* removeTree(Tree *T, char target);
/*
Prosedur untuk menghapus subpohon T dengan titik data target
*/

int height(Tree *T);
/*
Menghitung kedalaman maksimum dari tree
*/

int numNode(Tree*T);
/*
Menghitung banyaknya node (parent) pada suatu pohon, atau banyaknya
titik data
*/

void printPrefix(Tree *T);
/*
Mengeluarkan output berupa urutan prefix
*/


#endif