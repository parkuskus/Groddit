#include <stdio.h>
#include <stdlib.h>
#include "../../header/adtTree.h"

/*
Driver main untuk melakukan testing terhadap ADT Tree
*/

int main() {
    Tree* root = createTree('A');
    addChild(root, 'A', 'B');
    addChild(root, 'A', 'C');
    addChild(root, 'B', 'D');
    addChild(root, 'B', 'E');
    addChild(root, 'C', 'F');

    printf("Struktur pohon:\n");
    printTree(root,0);

    printf("%d\n",numNode(root));

    printf("Tinggi Pohon : %d\n\n",height(root));
    printf("Urutan Prefix : ");
    printPrefix(root);

    printf("\n\n");
    printf("Menghilangkan B dan F: "  );

    root = removeTree (root,'B');
    root = removeTree (root, 'F');
    printf("\n");
    printTree(root,0);
    printf("\n Tinggi Pohon sekarang : %d", height(root));
    return 0;
}
