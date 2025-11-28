#ifndef SAVE_AND_LOAD_H
#define SAVE_AND_LOAD_H

#include "adt/adt-sederhana/adt-sederhana.h"
#include "utils/mesin/mesinkarakter.h"
#include "adt/adt-list-linier/list-linier.h"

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
    List listOfComment, 
    List listOfPost, 
    List listOfSocial,
    List listOfSubgroddit,
    List listOfUser,
    List listofVote
);

/**
 * @brief mentimpan tipe data bentukan pada adt-sederhana ke dalam file-file pada folder konfigurasi 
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