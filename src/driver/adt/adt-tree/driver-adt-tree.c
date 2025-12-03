// #include <stdio.h>
// #include <stdlib.h>
// #include "header/adt/adt-tree/adt-tree.h"

// /*
// Driver main untuk melakukan testing terhadap ADT Tree
// */

// int main()
// {
//     Tree *root = createTree('A');
//     addChild(root, 'A', 'B');
//     addChild(root, 'A', 'C');
//     addChild(root, 'B', 'D');
//     addChild(root, 'B', 'E');
//     addChild(root, 'C', 'F');

//     printf("Struktur pohon:\n");
//     printTree(root, 0);

//     printf("Tinggi Pohon : %d\n\n", height(root));
//     printf("Urutan Prefix : ");
//     printPrefix(root);

//     printf("\n\n");
//     printf("Menghilangkan B dan F: ");

//     root = removeTree(root, 'B');
//     root = removeTree(root, 'F');
//     printf("\n");
//     printTree(root, 0);
//     printf("\n Tinggi Pohon sekarang : %d", height(root));
//     return 0;
// }
#include <stdio.h>
#include <stdlib.h>
<<<<<<< HEAD
#include <string.h>
#include "header/adt/adt-tree/adt-tree.h"
=======
#include "adt/adt-tree/adt-tree.h"
>>>>>>> e7993a5 (fix: fixing file path in src)

int main() {
    printf("===== TEST CREATE TREE (STRING) =====\n");

    // Root string
    Tree *root = createTree("Root");

    // Add some children
    addChild(root, "Root", "Folder1");
    addChild(root, "Root", "Folder2");
    addChild(root, "Root", "Folder3");

    addChild(root, "Folder1", "File_A");
    addChild(root, "Folder1", "File_B");

    addChild(root, "Folder2", "File_C");
    addChild(root, "Folder2", "Images");

    addChild(root, "Images", "img01.png");
    addChild(root, "Images", "img02.png");

    printf("\n===== PRINT TREE =====\n");
    printTree(root, 0);

    printf("\n===== PREFIX TRAVERSAL =====\n");
    printPrefix(root);

    printf("\nTree Height: %d\n", height(root));
    printf("Total Nodes: %d\n", numNode(root));

    printf("\n===== TEST SEARCH =====\n");
    Tree *found = foundTree(root, "Images");
    if (found) {
        printf("Node 'Images' ditemukan.\n");
    } else {
        printf("Node 'Images' TIDAK ditemukan.\n");
    }

    found = foundTree(root, "NotExist");
    if (found) {
        printf("Node 'NotExist' ditemukan (ERROR)\n");
    } else {
        printf("Node 'NotExist' tidak ditemukan (benar)\n");
    }

    printf("\n===== TEST REMOVE SUBTREE =====\n");
    printf("Menghapus subtree 'Folder2'...\n");
    root = removeTree(root, "Folder2");

    printf("\nTree setelah remove:\n");
    printTree(root, 0);

    printf("\nHeight now: %d\n", height(root));
    printf("Nodes now: %d\n", numNode(root));

    printf("\n===== TEST SAVE TREE TO FILE =====\n");
    saveTreeToFile(root, "tree_saved.txt");
    printf("Tree disimpan ke file: tree_saved.txt\n");

    printf("\n===== TEST LOAD TREE FROM FILE =====\n");
    Tree *loaded = loadTreeFromFile("tree_saved.txt");

    printf("\nTree hasil load:\n");
    printTree(loaded, 0);

    printf("\nPrefix load:\n");
    printPrefix(loaded);

    printf("\nHeight loaded: %d\n", height(loaded));
    printf("Nodes loaded: %d\n", numNode(loaded));

    printf("\n===== FREE MEMORY =====\n");
    deleteSubTree(root);
    deleteSubTree(loaded);

    printf("Semua memory dibebaskan.\n");

    return 0;
}
