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
Subgroddit makeSubgroddit (char* subgroddit_id, char* name);

//=== GETTER ===
/**
 * @brief Mengambil elemen subgroddit_id dari tipe bentukan subgroddit
 * @param User
 */
char* getSubgrodditId(Subgroddit subgroddit);

/**
 * @brief Mengambil elemen name dari tipe bentukan subgroddit
 * @param User
 */
char* getSubgrodditName(Subgroddit subgroddit);

//=== SETTER ===
/*Pada subgroddti, setter tidak dibuat karena operasi subgroddit terbatas pada pembuatan dan penghapusan
  sementara tidak ada proses perubahan elemen pada subgroddit. */

//=== OPERATION ===
/**
 * @brief Menampilkan setiap elemen tipe bentukan
 * @param subgroddit
 */
void displaySubgroddit (Subgroddit subgroddit);

/**
 * @brief Memebebaskan memori subgroddit pada saat subgroddit dihapus
 * @param subgroddit
 */
void freeSubgroddit (Subgroddit subgroddit);


#endif