#include <stdio.h>
#include <stdlib.h>
#include "adt/adt-graph/adt-graph.h"
/* ADT Graph TESTING */

int main()
{
    
    char* userPath = 'isiSendiri';
    char* socialPath = 'isiSendiri';
    UserMapping map = loadUsers(userPath);
    Graph G = initGraphFromUserList(map);
    loadEdgesFromCSV(&G,map,socialPath);
    printGraph(G);
    printMatrix(G);
    printf("Banyak followe user ID 007 adalah : %d",countFollower(G,map,"USER007"));
    // G = addVertex(G, 'K');
    // G = addVertex(G, 'S');
    // G = addVertex(G, 'G');
    // G = addVertex(G, 'L');
    // G = addVertex(G, 'A');
    // G = addVertex(G, 'T');

    // // Tambahkan edge (graf berarah)
    // G = addEdge(G, 'K', 'S');
    // G = addEdge(G, 'S', 'T');
    // G = addEdge(G, 'S', 'G');
    // G = addEdge(G, 'G', 'L');
    // G = addEdge(G, 'L', 'A');

    // printf("Adjacency Matrix:\n");
    // for (int i = 0; i < G.numVertex; i++)
    // {
    //     for (int j = 0; j < G.numVertex; j++)
    //     {
    //         printf("%d ", G.matriksTetangga[i][j]);
    //     }
    //     printf("\n");
    // }

    // printf("\n=== BFS dari vertex K ===\n\n");

    // int numLevels;
    // int *levelSize;
    // char **hasilBFS = bfsAlgorithm(G, 'K', &numLevels, &levelSize);
    // for (int i = 0; i < numLevels; i++)
    // {
    //     int count = 0;
    //     for (int j = 0; j < levelSize[i]; j++)
    //     {
    //         printf("%c", hasilBFS[i][j]);
    //     }
    //     printf("\n");
    // }
    // printf("\nEdges pada Graf : \n");
    // printGraph(G);

    // printf("\nSetelah Remove Vertex S :\n ");
    // removeVertex(G, 'S');

    // printGraph(G);

    // printf("\nSetelah Remove Ede G - > L : \n");
    // removeEdge(G, 'G', 'L');
    // printGraph(G);
    // // FreeGraph(G);
    // // free(hasilBFS);
    // return 0;
}
