#include "../../header/adt/adt-sederhana/subgroddit.h"
#include <stdlib.h>
#include <stdio.h>

//=== KONSTRUKTOR ===

Subgroddit makeSubgroddit(char *subgrodditId, char *name)
{
    Subgroddit s;
    int len;

    // subgrodditId
    len = str_length(subgrodditId);
    s.subgrodditId = malloc(len + 1);
    str_copy(s.subgrodditId, subgrodditId);

    // name
    len = str_length(name);
    s.name = malloc(len + 1);
    str_copy(s.name, name);

    return s;
}

//=== GETTER ===
char *getSubgrodditId(Subgroddit subgroddit)
{
    return subgroddit.subgrodditId;
}

char *getSubgrodditName(Subgroddit subgroddit)
{
    return subgroddit.name;
}

//=== OPERATION ===
void displaySubgroddit(Subgroddit subgroddit)
{
    printf("Subgroddit ID : %s\n", subgroddit.subgrodditId);
    printf("Name          : %s\n", subgroddit.name);
}

void freeSubgroddit(Subgroddit subgroddit)
{
    free(subgroddit.subgrodditId);
    free(subgroddit.name);
}
