#ifndef SUBGRODDIT_H
#define SUBGRODDIT_H

#include "../adt-list-linier/list-linier.h"
#include "../../utils/string/stringOperation.h"

typedef struct Subgroddit
{
    char *subgrodditId;
    char *name;
} Subgroddit;

typedef struct SubgrodditList
{
    List subgrodditList;
} SubgrodditList;

//=== KONSTRUKTOR ===
/**
 * @brief Membuat tipe bentuka subgroddit
 * @param subgrodditId id yang menandakan urutan dari pembuatan subgroddit
 * @param name
 */
Subgroddit makeSubgroddit (char* subgrodditId, char* name);

//=== GETTER ===
/**
 * @brief Mengambil elemen subgrodditId dari tipe bentukan subgroddit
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