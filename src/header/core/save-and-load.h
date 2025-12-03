#ifndef SAVE_AND_LOAD_H
#define SAVE_AND_LOAD_H

#include <sys/stat.h>
#include "adt/adt-sederhana/adt-sederhana.h"
#include "utils/mesin/mesinkarakter.h"
#include "utils/mesin/mesinkata.h"
#include "adt/adt-list-linier/list-linier.h"
#include "utils/string/stringConcat.h"
#include "utils/string/stringOperation.h"
#include "core/database.h"
#include "adt/adt-graph/adt-graph.h"
#include "adt/adt-tree/adt-tree.h"
#include "utils/wordutils.h"

/*=== Fungsi Bantu Untuk Parsing CSV ===*/
Tree *loadTreeFromCSV(const char *filename) ;

/**
 * @brief mengolah file-file pada folder konfigurasi ke dalam tipe data bentukan pada adt-sederhana
 * @param folderName
 * @param treeOfComment
 * @param listOfPost
 * @param graphOfSocial
 * @param listOfSubgroddit
 * @param listOfUser
 * @param listOfVote
 */
void load (
    char *folderName, 
    Tree **treeOfComment, 
    List *listOfPost, 
    Graph *graphOfSocial,
    List *listOfSubgroddit,
    List *listOfUser,
    List *listOfVote
);

/**
 * @brief menyimpan tipe data bentukan pada adt-sederhana ke dalam file-file pada folder konfigurasi 
 * @param folderName
 * @param treeOfComment
 * @param listOfPost
 * @param graphOfSocial
 * @param listOfSubgroddit
 * @param listOfUser
 * @param listOfVote
 */
void save (
    char *folderName, 
    Tree treeOfComment, 
    List listOfPost, 
    Graph graphOfSocial,
    List listOfSubgroddit,
    List listOfUser,
    List listofVote
);

#endif