#include <stdio.h>
#include <stdlib.h>
#include "adt/adt-graph/adt-graph.h"
#include <string.h>

Graph createGraph(int V)
{
    Graph G;

    G.numVertex = V;                                   // Inisialisasi banyak Edge
    G.daftarVertex = (char *)malloc(V * sizeof(char)); // Inisialisasi daftarVertex
    for (int i = 0; i < V; i++)
    {
        G.daftarVertex[i] = '\0';
    }
    G.matriksTetangga = (int **)malloc(V * sizeof(int *)); // Inisialisasi Matriks tetangga

    for (int i = 0; i < V; i++)
    {
        G.matriksTetangga[i] = (int *)calloc(V, sizeof(int));
    }
    return G;
}

Graph addVertex(struct Graph G, char NewVertex)
{
    int newSize = G.numVertex + 1;
    G.daftarVertex = (char *)realloc(G.daftarVertex, newSize * sizeof(char));
    G.daftarVertex[newSize - 1] = NewVertex;
    G.matriksTetangga = (int **)realloc(G.matriksTetangga, newSize * sizeof(int *));
    for (int i = 0; i < newSize - 1; i++)
    {
        G.matriksTetangga[i] = (int *)realloc(G.matriksTetangga[i], newSize * sizeof(int));
        G.matriksTetangga[i][newSize - 1] = 0;
    }
    G.matriksTetangga[newSize - 1] = (int *)calloc(newSize, sizeof(int));
    G.numVertex = newSize;
    return G;
}

Graph addEdge(struct Graph G, char Vi, char Vj)
{
    int i = -1;
    int j = -1;
    for (int k = 0; k < G.numVertex; k++)
    {
        if (i != -1 && j != -1)
            break;
        if (Vi == G.daftarVertex[k])
            i = k;
        if (Vj == G.daftarVertex[k])
            j = k;
    }
    if (i != -1 && j != -1)
    {
        G.matriksTetangga[i][j] = 1;
    }
    return G;
}

int findVertexIndex(Graph G, char Vi)
{
    for (int i = 0; i < G.numVertex; i++)
    {
        if (G.daftarVertex[i] == Vi)
        {
            return i;
        }
    }
    return -1;
}

Graph removeVertex(Graph G, char Vi)
{
    int index = findVertexIndex(G, Vi);
    if (index == -1)
    {
        return G;
    }

    int n = G.numVertex;
    for (int i = index; i < n - 1; i++)
    {
        G.daftarVertex[i] = G.daftarVertex[i + 1];
    }
    G.daftarVertex = (char *)realloc(G.daftarVertex, (n - 1) * sizeof(char));

    free(G.matriksTetangga[index]);
    for (int i = index; i < n - 1; i++)
    {
        G.matriksTetangga[i] = G.matriksTetangga[i + 1];
    }

    G.matriksTetangga = (int **)realloc(G.matriksTetangga, (n - 1) * sizeof(int *));
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = index; j < n - 1; j++)
        {
            G.matriksTetangga[i][j] = G.matriksTetangga[i][j + 1];
        }
        G.matriksTetangga[i] = (int *)realloc(G.matriksTetangga[i], (n - 1) * sizeof(int));
    }
    G.numVertex--;
    return G;
}

Graph removeEdge(Graph G, char Vi, char Vj)
{
    int i = findVertexIndex(G, Vi);
    int j = findVertexIndex(G, Vj);
    if (i != -1 && j != -1)
    {
        G.matriksTetangga[i][j] = 0;
    }
    return G;
}

void freeGraph(Graph G)
{
    for (int i = 0; i < G.numVertex; i++)
        free(G.matriksTetangga[i]);
    free(G.matriksTetangga);
    free(G.daftarVertex);
}

int banyakTetangga(Graph G, char Vi)
{
    int total = 0;
    int index = findVertexIndex(G, Vi);
    for (int i = 0; i < G.numVertex; i++)
    {
        if (G.matriksTetangga[i][index] == 1 || G.matriksTetangga[index][i] == 1)
        {
            total++;
        }
    }
    return total;
}

void printGraph(Graph G)
{

    for (int i = 0; i < G.numVertex; i++)
    {
        int count = 0;
        for (int j = 0; j < G.numVertex; j++)
        {
            if (G.matriksTetangga[i][j] == 1)
            {
                printf("%c -> %c \n", G.daftarVertex[i], G.daftarVertex[j]);
                count++;
            }
        }
    }
    printf("\n");
}

void printMatrix(Graph G)
{
    for (int i = 0; i < G.numVertex; i++)
    {
        for (int j = 0; j < G.numVertex; j++)
        {
            printf("%d ", G.matriksTetangga[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

Graph loadGraphFromFile(const char *filename)
{
    FILE *f = fopen(filename, "r");
    if (!f)
    {
        printf("Error: file tidak ditemukan!\n");
        return createGraph(0);
    }

    int V;
    fscanf(f, "%d", &V);

    Graph G = createGraph(V);

    for (int i = 0; i < V; i++)
    {
        fscanf(f, " %c", &G.daftarVertex[i]);
    }

    char Vi, Vj;
    while (fscanf(f, " %c %c", &Vi, &Vj) == 2)
    {
        G = addEdge(G, Vi, Vj);
    }

    fclose(f);
    return G;
}

void saveGraphToFile(Graph G, const char *filename)
{
    FILE *f = fopen(filename, "w");
    if (!f)
    {
        printf("Error: tidak dapat menulis file!\n");
        return;
    }

    fprintf(f, "%d\n", G.numVertex);

    for (int i = 0; i < G.numVertex; i++)
    {
        fprintf(f, "%c ", G.daftarVertex[i]);
    }
    fprintf(f, "\n");

    for (int i = 0; i < G.numVertex; i++)
    {
        for (int j = 0; j < G.numVertex; j++)
        {
            if (G.matriksTetangga[i][j] == 1)
            {
                fprintf(f, "%c %c\n", G.daftarVertex[i], G.daftarVertex[j]);
            }
        }
    }

    fclose(f);
}

char **bfsAlgorithm(Graph G, char Vi, int *numLevels, int **levelSize)
{
    int visited[G.numVertex];
    for (int i = 0; i < G.numVertex; i++)
        visited[i] = 0;

    int curr = 0;
    int total = G.numVertex;

    int **result = (int **)malloc(G.numVertex * sizeof(int *));
    *levelSize = (int *)malloc(G.numVertex * sizeof(int));
    int first_index = findVertexIndex(G, Vi);
    if (first_index == -1)
    {
        *numLevels = 0;
        return NULL;
    }

    result[0] = (int *)malloc(sizeof(int));
    result[0][0] = first_index;
    (*levelSize)[0] = 1;

    visited[first_index] = 1;
    total--;

    while (total > 0)
    {
        int newSize = 0;
        result[curr + 1] = NULL;

        for (int i = 0; i < (*levelSize)[curr]; i++)
        {
            int v = result[curr][i];
            for (int j = 0; j < G.numVertex; j++)
            {
                if ((G.matriksTetangga[v][j] == 1 || G.matriksTetangga[j][v] == 1) && !visited[j])
                {
                    newSize++;
                    result[curr + 1] = (int *)realloc(result[curr + 1], newSize * sizeof(int));
                    result[curr + 1][newSize - 1] = j;
                    visited[j] = 1;
                }
            }
        }
        if (newSize == 0)
            break;

        (*levelSize)[curr + 1] = newSize;
        total -= newSize;
        curr++;
    }

    *numLevels = curr + 1;
    char **final = (char **)malloc((*numLevels) * sizeof(char *));
    for (int i = 0; i < *numLevels; i++)
    {
        final[i] = (char *)malloc((*levelSize)[i] * sizeof(char));
        for (int j = 0; j < (*levelSize)[i]; j++)
        {
            final[i][j] = G.daftarVertex[result[i][j]];
        }
        free(result[i]);
    }
    free(result);

    return final;
}

UserMapping loadUsers(const char *filename)
{
    FILE *f = fopen(filename, "r");
    if (!f)
    {
        printf("Error membuka file user.csv\n");
        exit(1);
    }

    UserMapping map;
    map.count = 0;
    char buffer[256];
    fgets(buffer, sizeof(buffer), f);

    while (fgets(buffer, sizeof(buffer), f))
    {
        map.count++;
    }

    rewind(f);
    fgets(buffer, sizeof(buffer), f);

    map.listUserString = malloc(map.count * sizeof(char *));
    map.listUserChar = malloc(map.count * sizeof(char));

    int i = 0;
    while (fgets(buffer, sizeof(buffer), f))
    {
        char user_id[32];

        // Ambil kolom 1 saja (pisahinhy pake koma)
        sscanf(buffer, "%31[^,]", user_id);

        map.listUserString[i] = strdup(user_id);
        map.listUserChar[i] = (char)('0' + i); // mapping char: 0,1,2...

        i++;
    }

    fclose(f);
    return map;
}

Graph initGraphFromUserList(UserMapping map)
{
    Graph G = createGraph(map.count);
    for (int i = 0; i < map.count; i++)
    {
        G.daftarVertex[i] = map.listUserChar[i];
    }
    return G;
}

int findUserIndex(UserMapping map, const char *user)
{
    for (int i = 0; i < map.count; i++)
    {
        if (strcmp(map.listUserString[i], user) == 0)
        {
            return i;
        }
    }
    return -1;
}

void loadEdgesFromCSV(Graph *G, UserMapping map, const char *filename)
{
    FILE *f = fopen(filename, "r");
    if (!f)
    {
        printf("Error saat membuka CSV\n");
        return;
    }
    char user[50], following[50];
    char header[100];
    fgets(header, sizeof(header), f);
    while (fscanf(f, "%[^,],%s\n", user, following) == 2)
    {
        int u = findUserIndex(map, user);
        int v = findUserIndex(map, following);
        if (u != -1 && v != -1)
        {
            *G = addEdge(*G, map.listUserChar[u], map.listUserChar[v]);
        }
    }
    fclose(f);
}

int isFollowing(Graph G, UserMapping map, const char *user1, const char *user2)
{
    int idx1 = findUserIndex(map, user1);
    int idx2 = findUserIndex(map, user2);
    if (idx1 == -1 || idx2 == -1)
    {
        return 0;
    }
    char v1 = map.listUserChar[idx1];
    char v2 = map.listUserChar[idx2];
    int i = findVertexIndex(G, v1);
    int j = findVertexIndex(G, v2);
    if (i == -1 || j == -1)
    {
        return 0;
    }
    return (G.matriksTetangga[i][j] == 1);
}

int isFollower(Graph G, UserMapping map, const char *user1, const char *user2)
{
    int idx1 = findUserIndex(map, user1);
    int idx2 = findUserIndex(map, user2);
    if (idx1 == -1 || idx2 == -1)
    {
        return 0;
    }
    char v1 = map.listUserChar[idx1];
    char v2 = map.listUserChar[idx2];
    int i = findVertexIndex(G, v1);
    int j = findVertexIndex(G, v2);
    if (i == -1 || j == -1)
    {
        return 0;
    }
    return (G.matriksTetangga[j][i] == 1);
}

int countFollowing(Graph G, UserMapping map, const char *user)
{
    int idx = findUserIndex(map, user);
    if (idx == -1)
    {
        return 0;
    }
    char v = map.listUserChar[idx];
    int i = findVertexIndex(G, v);
    int count = 0;
    for (int k = 0; k < G.numVertex; k++)
    {
        if (G.matriksTetangga[i][k] == 1)
            count++;
    }
    return count;
}

int countFollower(Graph G, UserMapping map, const char *user)
{
    int idx = findUserIndex(map, user);
    if (idx == -1)
    {
        return 0;
    }
    char v = map.listUserChar[idx];
    int i = findVertexIndex(G, v);
    int count = 0;
    for (int k = 0; k < G.numVertex; k++)
    {
        if (G.matriksTetangga[k][i] == 1)
            count++;
    }
    return count;
}
