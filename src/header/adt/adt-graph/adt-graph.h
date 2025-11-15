#ifndef ADTGRAPH_H
#define ADTGRAPH_H

/*
ADT Graf yang digunakan akan berdasarkan Adjcency Matrix, yaitu sebuah matriks
yang elemen - elemennya biner. Untuk matriks M[i][j]=1, maka ada edge dengan arah Vi -> Vj,
sebaliknya jika M[i][j]=0, maka tidak ada edge dengan arah Vi -> Vj, dengan Vi dan Vj 
menyatakan vertex dari suatu graf pada index i dan j
*/

typedef struct Graph{
    int numVertex;
    char* daftarVertex;
    int** matriksTetangga;
}Graph;


Graph createGraph(int V);
/*
CreateGraph(V) akan menginisiasi Graph baru dengan numVertex = V, kemudian DaftarVertex
semuanya berissi '\0' dan MatriksTetangga semua entrinya bernilai 0
*/

Graph addVertex(Graph G, char NewVertex);
/*
Menambahkan Vertex baru ke Graf G
*/ 

Graph addEdge(Graph G, char Vi,char Vj);
/*
Menambahkan Edge baru yaitu Vi -> vj ke Graf G, jika tidak ada Vi atau tidak ada Vj
, mengembalikan graf semula*/

int findVertexIndex(Graph G, char Vi);
/*
Mencari indeks disimpannya nilai char Vi
*/

Graph removeVertex(Graph G, char Vi);
/*
Menghilangkan sebuah Vertex Vi pada Graf G.
*/

Graph removeEdge(Graph G, char Vi,char Vj);
/*
Menghilangkan Edge yang menghubungan Vi -> Vj
*/

void freeGraph(Graph G);
/*
Free Graf G
*/

void printGraph(Graph G);
/*
Print Graf berdadarkan matriks tetangganya, jika M[i][j]=1, maka akan menghasilkan
output "Vi -> Vj", dimana Vi dan Vj adalah Vertex pada indeks i dan j . 
*/

void printMatrix(Graph G);
/*
Melakukan Print Matrix Tetangga yang membangun Graph G.
*/

Graph loadGraphFromFile(const char *filename);
/* 
Membaca graf dari file:
baris1: jumlah vertex
baris2: daftar vertex
baris berikut: semua pasangan edge "Vi Vj"
*/

void saveGraphToFile(Graph G, const char *filename);
/*
Menyimpan graf ke file, format sama seperti loader.
*/

char **bfsAlgorithm(Graph G, char Vi, int *numLevels, int **levelSize); 
/*
Menjalankan Algoritma Breadth First Search, yang secara langsung juga memisahkan 
queue berdasarkan 'level'.
*/


#endif