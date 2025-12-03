#include <stdio.h>
#include "adt/adt-list-linier/list-linier.h"
#include "adt/adt-sederhana/post.h"
#include "adt/adt-sederhana/datetime.h"
#include "utils/string/stringOperation.h"


/*
gcc -o a src/driver/adt/adt-list-linier/driver-adt-list-linier-eltype.c  src/adt/adt-list-linier/list-linier.c src/utils/mesin/mesinkata.c src/utils/mesin/mesinkarakter.c src/utils/string/stringConcat.c src/utils/string/stringOperation.c src/adt/adt-sederhana/post.c src/adt/adt-sederhana/comment.c src/adt/adt-sederhana/subgroddit.c src/adt/adt-sederhana/vote.c src/adt/adt-sederhana/social.c src/adt/adt-sederhana/user.c src/adt/adt-sederhana/datetime.c src/utils/stringutils.c -I src/header
*/

ElType makeElTypePostHelper(Post p) {
    ElType e;
    e.data_type = ENUM_TYPE_POST;
    e.Element.post = p;
    return e;
}

int main() {
    printf("========================================\n");
    printf("      TESTING LIST WITH POST TYPE       \n");
    printf("========================================\n\n");

    List L;
    CreateList(&L);

    // Create sample posts
    Post p1 = makePost(
        "POST001", "SUB01", "USER01",
        "Hello World",
        "This is my first post!",
        makeTime(2024, 1, 1, 10, 20, 30),
        10, 2
    );

    Post p2 = makePost(
        "POST002", "SUB02", "USER09",
        "Daily Update",
        "Today I learned about linked lists.",
        makeTime(2024, 1, 2, 9, 0, 0),
        5, 0
    );

    Post p3 = makePost(
        "POST003", "SUB01", "USER22",
        "Announcement",
        "Welcome to our new community!",
        makeTime(2024, 1, 5, 15, 45, 0),
        22, 1
    );

    printf("=== InsertFirst p1 ===\n");
    insertFirst(&L, makeElTypePostHelper(p1));
    displayList(L);

    printf("\n=== InsertLast p2 ===\n");
    insertLast(&L, makeElTypePostHelper(p2));
    displayList(L);

    printf("\n=== InsertLast p3 ===\n");
    insertLast(&L, makeElTypePostHelper(p3));
    displayList(L);

    printf("\n=== Testing getElmt(1) ===\n");
    ElType mid = getElmt(L, 1);
    displayPost(mid.Element.post);

    printf("\n=== Testing indexOf(p2) ===\n");
    int idx = indexOf(L, makeElTypePostHelper(p2));
    printf("Index of POST002 should be 1 → %d\n", idx);

    printf("\n=== deleteFirst ===\n");
    ElType del;
    deleteFirst(&L, &del);
    printf("Deleted Post:\n");
    displayPost(del.Element.post);
    freePost(del.Element.post); // avoid memory leak

    printf("\nRemaining List:\n");
    displayList(L);

    printf("\n=== deleteLast ===\n");
    deleteLast(&L, &del);
    printf("Deleted Post:\n");
    displayPost(del.Element.post);
    freePost(del.Element.post);

    printf("\nRemaining List:\n");
    displayList(L);

    // Concat test
    printf("\n=== Test concat ===\n");

    List A, B, C;
    CreateList(&A);
    CreateList(&B);

    insertLast(&A, makeElTypePostHelper(p1));
    insertLast(&A, makeElTypePostHelper(p2));
    insertLast(&B, makeElTypePostHelper(p3));

    printf("A = "); displayList(A);
    printf("B = "); displayList(B);

    C = concat(A, B);
    printf("C = concat(A, B) = ");
    displayList(C);

    while (!isEmpty(C)) {
        deleteFirst(&C, &del);
    }

    printf("\n=== ALL TESTS COMPLETED SUCCESSFULLY ===\n");
    return 0;
}
