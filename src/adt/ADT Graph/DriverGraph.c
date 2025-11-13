#include <stdio.h>
#include <stdlib.h>
#include "../../header/adtGraph.h"

/* ADT Graph TESTINg */


int main() {
    Graph G = CreateGraph(0);

    // Tambahkan vertex
    G=AddVertex(G,'K');
    G=AddVertex(G,'S');
    G=AddVertex(G,'G');
    G=AddVertex(G,'L');
    G=AddVertex(G,'A');
    G=AddVertex(G,'T');

    // Tambahkan edge (graf berarah)
    G=AddEdge(G,'K','S');
    G=AddEdge(G,'S','T');
    G=AddEdge(G,'S','G');
    G=AddEdge(G,'G','L');
    G=AddEdge(G,'L','A');

    printf("Adjacency Matrix:\n");
    for (int i = 0; i < G.numVertex; i++) {
        for (int j = 0; j < G.numVertex; j++) {
            printf("%d ", G.MatriksTetangga[i][j]);
        }
        printf("\n");
    }

    printf("\n=== BFS dari vertex K ===\n\n");

    int numLevels; int *levelSize;
    char **hasilBFS = BFS(G, 'K', &numLevels, &levelSize);
    for(int i = 0 ; i < numLevels; i++){
        int count=0;
        for(int j = 0 ; j < levelSize[i]; j++){
            printf("%c",hasilBFS[i][j]);   
        }
        printf("\n");
    }
    printf("\nEdges pada Graf : \n");
    PrintGraph(G);

    printf("\nSetelah Remove Vertex S :\n ");
    RemoveVertex(G,'S');

    PrintGraph(G);

    printf("\nSetelah Remove Ede G - > L : \n");
    RemoveEdge(G,'G','L');
    PrintGraph(G);
    //FreeGraph(G);
    //free(hasilBFS);
    return 0;
}
