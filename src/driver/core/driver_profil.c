#include <stdio.h>
#include <stdlib.h>
#include "adt/adt-list-linier/list-linier.h"
#include "adt/adt-sederhana/adt-sederhana.h"
#include "core/profil.h"

// Perintah untuk menjalankan driver test
// cd 'C:\Users\aufar\OneDrive\Dokumen\if2110-tubes-2025-k02-k-1'; gcc -I src -I src/header -o .\driver_profil.exe src\driver\core\driver_profil.c src\core\profil.c src\adt\adt-list-linier\list-linier.c src\adt\adt-sederhana\user.c src\adt\adt-sederhana\post.c src\adt\adt-sederhana\comment.c src\adt\adt-sederhana\vote.c src\adt\adt-sederhana\social.c src\adt\adt-sederhana\subgroddit.c src\adt\adt-sederhana\datetime.c src\adt\adt-graph\adt-graph.c src\utils\string\stringOperation.c src\utils\mesin\mesinkata.c src\utils\mesin\mesinkarakter.c; .\driver_profil.exe

// Driver test untuk fungsi-fungsi di profil.c
int main()
{
    // --- Siapkan sample DateTime ---
    DateTime dt = makeTime(1, 0, 2025, 10, 30);

    // --- Buat beberapa user ---
    User u1 = makeuser("USER001", "alice", "pwd", 10, dt);
    User u2 = makeuser("USER002", "bob", "pwd", 5, dt);

    // --- UserList ---
    UserList ul;
    CreateList(&ul.userList);
    ElType e;
    e.data_type = ENUM_TYPE_USER;
    e.Element.user = u1;
    insertLast(&ul.userList, e);
    e.Element.user = u2;
    insertLast(&ul.userList, e);

    printf("-- Testing isUserExistInList / copyProfil --\n");
    printf("isUserExistInList(alice): %s\n", isUserExistInList(ul, "alice") ? "true" : "false");
    printf("isUserExistInList(charlie): %s\n", isUserExistInList(ul, "charlie") ? "true" : "false");

    User copy;
    copyProfil(ul, "bob", &copy);
    printf("Copied profile for 'bob':\n");
    displayUser(copy);

    // --- CommentList: create comments authored by alice and bob ---
    CommentList cl;
    CreateList(&cl.commentList);
    Comment cm1 = makeComment(1, "POST001", "alice", -1, "Nice", 0, 0);
    Comment cm2 = makeComment(2, "POST002", "bob", -1, "Ok", 0, 0);
    Comment cm3 = makeComment(3, "POST001", "alice", -1, "Agree", 0, 0);
    e.data_type = ENUM_TYPE_COMMENT;
    e.Element.comment = cm1;
    insertLast(&cl.commentList, e);
    e.Element.comment = cm2;
    insertLast(&cl.commentList, e);
    e.Element.comment = cm3;
    insertLast(&cl.commentList, e);

    int aliceComments = hitungComment(cl, u1);
    int bobComments = hitungComment(cl, u2);
    printf("-- Testing hitungComment --\n");
    printf("alice comments: %d (expected 2)\n", aliceComments);
    printf("bob comments: %d (expected 1)\n", bobComments);

    // --- PostList for hitungPost (use real Post elements) ---
    // create three posts to use in multiple lists
    Post p1 = makePost("POST001", "subA", "alice", "Title A", "Content A", dt, 5, 0);
    Post p2 = makePost("POST002", "subB", "bob", "Title B", "Content B", dt, 3, 0);
    Post p3 = makePost("POST003", "subC", "alice", "Title C", "Content C", dt, 7, 0);
    Post p4 = makePost("POST004", "subD", "alice", "Title D", "Content D", dt, 7, 0);

    PostList pl_authors;
    CreateList(&pl_authors.postList);
    e.data_type = ENUM_TYPE_POST;
    e.Element.post = p1; // POST001 by alice
    insertLast(&pl_authors.postList, e);
    e.Element.post = p2; // POST002 by bob
    insertLast(&pl_authors.postList, e);
    e.Element.post = p3; // POST003 by alice
    insertLast(&pl_authors.postList, e);
    e.Element.post = p4; // POST004 by alice
    insertLast(&pl_authors.postList, e);

    int alicePosts = hitungPost(pl_authors, u1);
    int bobPosts = hitungPost(pl_authors, u2);
    printf("-- Testing hitungPost --\n");
    printf("alice posts: %d (expected 3)\n", alicePosts);
    printf("bob posts: %d (expected 1)\n", bobPosts);

    // --- PostList for getLast3Post ---
    PostList pl_posts;
    CreateList(&pl_posts.postList);
    e.data_type = ENUM_TYPE_POST;
    e.Element.post = p1;
    insertLast(&pl_posts.postList, e);
    e.Element.post = p2;
    insertLast(&pl_posts.postList, e);
    e.Element.post = p3;
    insertLast(&pl_posts.postList, e);
    e.Element.post = p4;
    insertLast(&pl_posts.postList, e);

    // add several more posts by other users to enlarge the global list
    Post p5 = makePost("POST005", "subA", "carol", "Title E", "Content E", dt, 1, 0);
    Post p6 = makePost("POST006", "subB", "dave", "Title F", "Content F", dt, 2, 0);
    Post p7 = makePost("POST007", "subA", "erin", "Title G", "Content G", dt, 0, 0);
    Post p8 = makePost("POST008", "subC", "frank", "Title H", "Content H", dt, 4, 0);
    e.Element.post = p5;
    insertLast(&pl_posts.postList, e);
    e.Element.post = p6;
    insertLast(&pl_posts.postList, e);
    e.Element.post = p7;
    insertLast(&pl_posts.postList, e);
    e.Element.post = p8;
    insertLast(&pl_posts.postList, e);

    // Verify getLast3PostByUser returns posts authored by 'alice'
    Post ra, rb, rc;
    getLast3PostByUser(pl_posts, "alice", &ra, &rb, &rc);
    printf("\n-- Verifying getLast3PostByUser for 'alice' --\n");
    printf("last3 by alice: %s, %s, %s\n", ra.postId, rb.postId, rc.postId);
    int ok = 1;
    if (strcmp(ra.authorId, "alice") != 0)
        ok = 0;
    if (strcmp(rb.authorId, "alice") != 0)
        ok = 0;
    if (strcmp(rc.authorId, "alice") != 0)
        ok = 0;
    printf("Verification: %s\n", ok ? "PASS" : "FAIL");

    // --- Minimal graph and mapping (empty) for profil calls ---
    Graph G = createGraph(0);
    UserMapping map;
    map.count = 0;
    map.listUserChar = NULL;
    map.listUserString = NULL;

    // Access user (the logged-in user used for isFollowing tests)
    User accessUser = u2; // bob

    // --- SubgrodditList: create subgroddits referenced by posts ---
    SubgrodditList sl;
    CreateList(&sl.subgrodditList);
    Subgroddit sA = makeSubgroddit("subA", "Sub A");
    Subgroddit sB = makeSubgroddit("subB", "Sub B");
    Subgroddit sC = makeSubgroddit("subC", "Sub C");
    Subgroddit sD = makeSubgroddit("subD", "Sub D");
    e.data_type = ENUM_TYPE_SUBGGRODDIT;
    e.Element.subgroddit = sA;
    insertLast(&sl.subgrodditList, e);
    e.Element.subgroddit = sB;
    insertLast(&sl.subgrodditList, e);
    e.Element.subgroddit = sC;
    insertLast(&sl.subgrodditList, e);
    e.Element.subgroddit = sD;
    insertLast(&sl.subgrodditList, e);

    printf("\n--- profil: not logged in ---\n");
    profil("alice", false, accessUser, ul, cl, pl_posts, G, map, sl);

    printf("\n--- profil: user not found ---\n");
    profil("charlie", true, accessUser, ul, cl, pl_posts, G, map, sl);

    printf("\n--- profil: user with <3 posts ---\n");
    // create a small post list with only 2 posts
    PostList pl_two;
    CreateList(&pl_two.postList);
    e.data_type = ENUM_TYPE_POST;
    e.Element.post = p1;
    insertLast(&pl_two.postList, e);
    e.Element.post = p2;
    insertLast(&pl_two.postList, e);
    profil("alice", true, accessUser, ul, cl, pl_two, G, map, sl);

    printf("\n--- profil: user with >=3 posts ---\n");
    profil("alice", true, accessUser, ul, cl, pl_posts, G, map, sl);

    return 0;
}
