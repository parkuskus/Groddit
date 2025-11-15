#ifndef SUBGRODDIT_H
#define SUBGRODDIT_H

#include "../adt-list-linier/list-linier.h"

typedef struct Subgroddit
{
    char *subgroddit_id;
    char *name;
} Subgroddit;

typedef struct SubgrodditList
{
    List subgroddit_list;
} SubgrodditList;

//=== KONSTRUKTOR ===
/**
 * @brief Membuat tipe bentuka subgroddit
 * @param subgroddit_id id yang menandakan urutan dari pembuatan subgroddit
 * @param name
 */
Subgroddit makeSubgroddit(char *subgroddit_id, char *name);
#endif