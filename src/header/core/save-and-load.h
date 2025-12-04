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
#include "utils/stringutils.h"

/*=== Fungsi Bantu Untuk Parsing CSV ===*/
/**
 * @brief Menemukan komentar dengan id yang diminta pada suatu tree
 * @param tree
 * @param comment_id
 * @param addressOfTree tempat alamat dari komentar yang ditemukan disimpan
 * @return true and false, juga alamat dari addressOfTree
 */
boolean findCommentInTree(Tree *tree, int comment_id, Tree **addressOfTree);

/**
 * @brief Menemukan indeks tree of comments yang memiliki komentar dengan id dan post id tertentu.
 * @param treeOfComments
 * @param comment_id
 * @param comment_post_id
 * @param addressOfTree tempat alamat dari komentar yang ditemukan disimpan
 *  
 */
int findIdxCommentinList(List treeOfComments, int comment_id, char *comment_post_id, Tree **addressOfTree);

/**
 * @brief mengolah file-file pada folder konfigurasi ke dalam tipe data bentukan pada adt-sederhana
 * @param folderName
 * @param treeOfComments
 * @param listOfPost
 * @param graphOfSocial
 * @param listOfSubgroddit
 * @param listOfUser
 * @param listOfVote
 */
void load (
    char *folderName, 
    List *treeOfComments, 
    List *listOfPost, 
    Graph *graphOfSocial,
    List *listOfSubgroddit,
    List *listOfUser,
    List *listOfVote
);

//=== FUNGSI BANTU SIMPAN GRAPH KE CSV ===
/**
 * @brief menulis graph ke dalam file csv
 * @param graph
 * @param listOfUser
 * @param filename
 */
void saveSocialGraphToCSV(Graph graph, List listOfUser, const char *filename); 

//=== FUNGSI BANTU SIMPAN TREE KE CSV
/**
 * @brief menulis tree ke dalam file csv
 * @param file stream dari file
 * @param treeOfComments
 */
void writeTreeToCSV(FILE *file, Tree *tree);

/**
 * @brief menyimpan tipe data bentukan pada adt-sederhana ke dalam file-file pada folder konfigurasi 
 * @param folderName
 * @param treeOfComments
 * @param listOfPost
 * @param graphOfSocial
 * @param listOfSubgroddit
 * @param listOfUser
 * @param listOfVote
 */
void save (
    char *folderName, 
    List treeOfComments, 
    List listOfPost, 
    Graph graphOfSocial,
    List listOfSubgroddit,
    List listOfUser,
    List listofVote
);
/**
 * @brief handler save untuk perintah.c
 */
void handleSave();

/**
 * @brief handler load untuk perintah.c
 */
void handleLoad();

#endif