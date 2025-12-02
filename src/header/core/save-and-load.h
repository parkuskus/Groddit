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

/**
 * @brief mengolah file-file pada folder konfigurasi ke dalam tipe data bentukan pada adt-sederhana
 * @param folderName
 * @param listOfComment
 * @param listOfPost
 * @param listOfSocial
 * @param listOfSubgroddit
 * @param listOfUser
 * @param listOfVote
 */
void load (
    char *folderName, 
    List *listOfComment, 
    List *listOfPost, 
    List *listOfSocial,
    List *listOfSubgroddit,
    List *listOfUser,
    List *listofVote
);

/**
 * @brief menyimpan tipe data bentukan pada adt-sederhana ke dalam file-file pada folder konfigurasi 
 * @param folderName
 * @param listOfComment
 * @param listOfPost
 * @param listOfSocial
 * @param listOfSubgroddit
 * @param listOfUser
 * @param listOfVote
 */
void save (
    char *folderName, 
    List listOfComment, 
    List listOfPost, 
    List listOfSocial,
    List listOfSubgroddit,
    List listOfUser,
    List listofVote
);

#endif