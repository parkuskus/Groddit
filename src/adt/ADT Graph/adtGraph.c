    #include <stdio.h>
#include <stdlib.h>
#include "../..//header/adtGraph.h"


Graph CreateGraph(int V){
    Graph G;

    G.numVertex=V;//Inisialisasi banyak Edge
    G.Daftarvertex=(char*)malloc(V * sizeof(char));//Inisialisasi Daftarvertex
    for(int i=0;i<V;i++){
        G.Daftarvertex[i]='\0';
    }
    G.MatriksTetangga=(int**)malloc(V*sizeof(int *));//Inisialisasi Matriks tetangga

    for(int i=0;i<V;i++){
        G.MatriksTetangga[i]=(int*)calloc(V,sizeof(int));
    }
    return G;
}

Graph AddVertex(struct Graph G, char NewVertex){
    int newSize=G.numVertex+1;
    G.Daftarvertex=(char*)realloc(G.Daftarvertex,newSize*sizeof(char));
    G.Daftarvertex[newSize-1]=NewVertex;
    G.MatriksTetangga=(int**)realloc(G.MatriksTetangga,newSize*sizeof(int*));
    for(int i=0;i<newSize-1;i++){
        G.MatriksTetangga[i]=(int*)realloc(G.MatriksTetangga[i],newSize*sizeof(int));
        G.MatriksTetangga[i][newSize-1]=0;
    }
    G.MatriksTetangga[newSize-1]=(int*)calloc(newSize,sizeof(int));
    G.numVertex=newSize;
    return G;
}

Graph AddEdge(struct Graph G, char Vi,char Vj){
    int i=-1;
    int j=-1;
    for(int k=0;k<G.numVertex;k++){
        if(i!=-1 && j!=-1) break;
        if(Vi==G.Daftarvertex[k]) i=k;
        if(Vj==G.Daftarvertex[k]) j=k;
    }
    if(i!=-1 && j!=-1){
        G.MatriksTetangga[i][j]=1;
    }
    return G;
}

int FindVertexIndex(Graph G, char Vi){
    for(int i=0;i<G.numVertex;i++){
        if(G.Daftarvertex[i]==Vi){
            return i;
        }
    }
    return -1;
}

Graph RemoveVertex(Graph G, char Vi){
    int index = FindVertexIndex(G,Vi);
    if(index==-1){
        return G;
    }

    int n = G.numVertex;
    for(int i = index ; i < n - 1 ; i++){
        G.Daftarvertex[i]=G.Daftarvertex[i+1];
    }
    G.Daftarvertex=(char*)realloc(G.Daftarvertex,(n-1)*sizeof(char));

    free(G.MatriksTetangga[index]); 
    for(int i = index ; i < n - 1 ; i ++){
        G.MatriksTetangga[i]=G.MatriksTetangga[i+1];
    }

    G.MatriksTetangga=(int**)realloc(G.MatriksTetangga,(n-1)*sizeof(int*));
    for(int i = 0 ; i < n - 1; i++){
        for(int j = index ; j < n - 1 ; j ++){
            G.MatriksTetangga[i][j]=G.MatriksTetangga[i][j+1];
        }
        G.MatriksTetangga[i]=(int*)realloc(G.MatriksTetangga[i],(n-1)*sizeof(int));
    }
    G.numVertex--;
    return G;
}


Graph RemoveEdge(Graph G, char Vi,char Vj){
    int i=FindVertexIndex(G,Vi);
    int j=FindVertexIndex(G,Vj);
    if(i!=-1 && j!=-1){
        G.MatriksTetangga[i][j]=0;
    }
    return G;
}

void FreeGraph(Graph G) {
    for (int i = 0; i < G.numVertex; i++)
        free(G.MatriksTetangga[i]);
    free(G.MatriksTetangga);
    free(G.Daftarvertex);
}

int BanyakTetangga(Graph G, char Vi){
    int total = 0;
    int index=FindVertexIndex(G,Vi);
    for(int i = 0 ; i < G.numVertex ; i++){
        if(G.MatriksTetangga[i][index] == 1 || G.MatriksTetangga[index][i] == 1){
            total++;
        }
    }
    return total;
}

void PrintGraph(Graph G){

    for(int i = 0 ; i < G.numVertex ; i ++){
        int count = 0;
        for(int j = 0 ; j < G. numVertex ; j ++){
            if(G.MatriksTetangga[i][j]==1){
                printf("%c -> %c \n",G.Daftarvertex[i],G.Daftarvertex[j]);
                count++;
            }
        }
    }
    printf("\n");
}


char **BFS(Graph G, char Vi, int *numLevels, int **levelSize) {
    int visited[G.numVertex];
    for (int i = 0; i < G.numVertex; i++) visited[i] = 0;

    int curr = 0;
    int total = G.numVertex;

    int **result = (int**)malloc(G.numVertex*sizeof(int*));
    *levelSize = (int*)malloc(G.numVertex* sizeof(int)); 
    int first_index = FindVertexIndex(G, Vi);
    if (first_index == -1) {
        *numLevels = 0;
        return NULL;
    }

    result[0] = (int*)malloc(sizeof(int));
    result[0][0] = first_index;
    (*levelSize)[0] = 1;

    visited[first_index] = 1;
    total--;

    while (total > 0) {
        int newSize = 0;
        result[curr + 1] = NULL;

        for (int i = 0; i < (*levelSize)[curr]; i++) {
            int v = result[curr][i];
            for (int j = 0; j < G.numVertex; j++) {
                if ((G.MatriksTetangga[v][j] == 1 || G.MatriksTetangga[j][v] == 1) && !visited[j]) {
                    newSize++;
                    result[curr + 1] = (int*)realloc(result[curr + 1], newSize * sizeof(int));
                    result[curr + 1][newSize - 1] = j;
                    visited[j] = 1;
                } 
            }
        }
        if (newSize == 0) break;

        (*levelSize)[curr + 1] = newSize;
        total -= newSize;
        curr++;
    }

    *numLevels = curr + 1;

    // ubah hasil ke char**
    char **final = (char**)malloc((*numLevels) * sizeof(char*));
    for (int i = 0; i < *numLevels; i++) {
        final[i] = (char*)malloc((*levelSize)[i] * sizeof(char));
        for (int j = 0; j < (*levelSize)[i]; j++) {
            final[i][j] = G.Daftarvertex[result[i][j]];
        }
        free(result[i]);
    }
    free(result);

    return final;
}
