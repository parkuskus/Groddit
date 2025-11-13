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
    char* Daftarvertex;
    int** MatriksTetangga;
}Graph;


Graph CreateGraph(int V);
/*
CreateGraph(V) akan menginisiasi Graph baru dengan numVertex = V, kemudian DaftarVertex
semuanya berissi '\0' dan MatriksTetangga semua entrinya bernilai 0
*/

Graph AddVertex(Graph G, char NewVertex);
/*
Menambahkan Vertex baru ke Graf G
*/ 

Graph AddEdge(Graph G, char Vi,char Vj);
/*
Menambahkan Edge baru yaitu Vi -> vj ke Graf G, jika tidak ada Vi atau tidak ada Vj
, mengembalikan graf semula*/

int FindVertexIndex(Graph G, char Vi);
/*
Mencari indeks disimpannya nilai char Vi
*/

Graph RemoveVertex(Graph G, char Vi);
/*
Menghilangkan sebuah Vertex Vi pada Graf G.
*/

Graph RemoveEdge(Graph G, char Vi,char Vj);
/*
Menghilangkan Edge yang menghubungan Vi -> Vj
*/

void FreeGraph(Graph G);
/*
Free Graf G
*/

void PrintGraph(Graph G);
/*
Print Graf berdadarkan matriks tetangganya, jika M[i][j]=1, maka akan menghasilkan
output "Vi -> Vj", dimana Vi dan Vj adalah Vertex pada indeks i dan j . 
*/

char **BFS(Graph G, char Vi, int *numLevels, int **levelSize); 
/*
Menjalankan Algoritma Breadth First Search, yang secara langsung juga memisahkan 
queue berdasarkan 'level'.
*/


#endif