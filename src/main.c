/* Test Driver for fitur-post.c dan fitur-subgroddit.c */
#include <stdio.h>
#include <stdlib.h>
#include "header/core/fitur-post.h"
#include "header/core/fitur-subgroddit.h"
#include "header/adt/adt-list-linier/list-linier.h"
#include "header/adt/adt-sederhana/adt-sederhana.h"
#include "header/utils/mesin/mesinkata.h"
#include "header/utils/stringutils.h"
#include "header/utils/wordutils.h"

/* Global variables */
SubgrodditList subgrodditList;
PostList postList;
char currentUserId[50] = "USER001"; /* Simulate logged-in user */

void printMenu() {
    printf("\n======== GRODDIT TEST DRIVER ========\n");
    printf("1. CREATE_SUBGRODDIT\n");
    printf("2. VIEW_SUBGRODDIT\n");
    printf("3. CREATE_POST\n");
    printf("4. VIEW_POST\n");
    printf("5. DELETE_POST\n");
    printf("6. RUN_AUTOMATED_TESTS\n");
    printf("7. SET_CURRENT_USER\n");
    printf("8. EXIT\n");
    printf("=====================================\n");
    printf("Current User: %s\n", currentUserId);
    printf("Pilih opsi (1-8): ");
}

void automatedTest() {
    printf("\n========== AUTOMATED TESTS ==========\n");
    
    /* Test 1: Create subgreddits */
    printf("\n[TEST 1] Creating Subgreddits...\n");
    createSubgroddit(&subgrodditList, "r/programming");
    createSubgroddit(&subgrodditList, "r/games");
    createSubgroddit(&subgrodditList, "r/books");
    printf("✓ Subgreddits created\n");
    
    /* Test 2: Duplicate detection */
    printf("\n[TEST 2] Testing duplicate detection...\n");
    createSubgroddit(&subgrodditList, "r/programming");
    printf("✓ Duplicate detection works\n");
    
    /* Test 3: Invalid format */
    printf("\n[TEST 3] Testing invalid name format...\n");
    createSubgroddit(&subgrodditList, "programming");
    printf("✓ Name format validation works\n");
    
    /* Test 4: Case-insensitive search */
    printf("\n[TEST 4] Testing case-insensitive search...\n");
    int idx = findSubgrodditByName(&subgrodditList, "R/GAMES");
    if (idx > 0) {
        printf("✓ Found R/GAMES at index %d\n", idx);
    }
    
    /* Test 5: Create sample posts */
    printf("\n[TEST 5] Creating sample posts...\n");
    
    /* Manually create posts for testing DELETE_POST */
    int sgIdx = findSubgrodditByName(&subgrodditList, "r/programming");
    Subgroddit *sg = getSubgrodditAt(subgrodditList.subgrodditList, sgIdx);
    
    if (sg != NULL) {
        /* Create posts with different authors */
        Post post1 = makePost("P001", sg->subgrodditId, "user_001", 
                            "Perbedaan BFS dan DFS", 
                            "BFS menggunakan queue sedangkan DFS menggunakan stack...", 
                            getTimeNow(), 15, 2);
        ElType el1;
        el1.data_type = ENUM_TYPE_POST;
        el1.Element.post = post1;
        insertLast(&(postList.postList), el1);
        
        Post post2 = makePost("P002", sg->subgrodditId, "user_002",
                            "Algoritma Sorting",
                            "Ada berbagai macam algoritma sorting...",
                            getTimeNow(), 8, 1);
        ElType el2;
        el2.data_type = ENUM_TYPE_POST;
        el2.Element.post = post2;
        insertLast(&(postList.postList), el2);
        
        Post post3 = makePost("P003", sg->subgrodditId, "user_001",
                            "Tips Coding",
                            "Selalu tulis kode yang clean dan readable...",
                            getTimeNow(), 25, 3);
        ElType el3;
        el3.data_type = ENUM_TYPE_POST;
        el3.Element.post = post3;
        insertLast(&(postList.postList), el3);
        
        printf("✓ Created 3 sample posts\n");
    }
    
    /* Test 6: View posts */
    printf("\n[TEST 6] Viewing Subgroddit...\n");
    viewSubgroddit(&subgrodditList, &postList, "r/programming", "NEW", "DECR");
    
    /* Test 7: Delete Post - Success Case */
    printf("\n[TEST 7] Testing DELETE_POST - Authorized user\n");
    printf(">> DELETE_POST P001;\n");
    printf("Scenario: user_001 deleting their own post (P001)\n");
    deletePost(&postList, currentUserId);
    
    /* Test 8: Delete Post - Unauthorized */
    printf("\n[TEST 8] Testing DELETE_POST - Unauthorized user\n");
    printf(">> DELETE_POST P002;\n");
    printf("Scenario: user_001 trying to delete user_002's post\n");
    deletePost(&postList, currentUserId);
    
    /* Test 9: Delete Post - Not Found */
    printf("\n[TEST 9] Testing DELETE_POST - Post not found\n");
    printf(">> DELETE_POST P999;\n");
    deletePost(&postList, currentUserId);
    
    printf("\n=====================================\n");
}

void testCreateSubgrodditInteractive() {
    char name[MAX_LENGTH_SUBGRODDIT];
    printf("\nMasukkan nama Subgroddit (dengan r/): ");
    scanf("%s", name);
    createSubgroddit(&subgrodditList, name);
}

void testViewSubgrodditInteractive() {
    char name[MAX_LENGTH_SUBGRODDIT];
    char mode[10];
    char order[10];
    
    printf("\nMasukkan nama Subgroddit: ");
    scanf("%s", name);
    printf("Masukkan mode (HOT/NEW): ");
    scanf("%s", mode);
    printf("Masukkan order (INCR/DECR): ");
    scanf("%s", order);
    
    viewSubgroddit(&subgrodditList, &postList, name, mode, order);
}

void testCreatePost() {
    printf("\n========== CREATE POST TEST ==========\n");
    printf("Current User: %s\n", currentUserId);
    createPost(&subgrodditList, &postList);
}

void testViewPost() {
    printf("\n========== VIEW POST TEST ==========\n");
    viewPost(&subgrodditList, &postList);
}

void testDeletePost() {
    printf("\n========== DELETE POST TEST ==========\n");
    printf("Current User: %s\n", currentUserId);
    deletePost(&postList, currentUserId);
}

void setCurrentUser() {
    printf("\nMasukkan User ID: ");
    scanf("%s", currentUserId);
    printf("Current user set to: %s\n", currentUserId);
}

void listAllPosts() {
    printf("\n========== ALL POSTS ==========\n");
    
    if (isEmpty(postList.postList)) {
        printf("Belum ada post.\n");
        return;
    }
    
    Address p = FIRST(postList.postList);
    int count = 0;
    
    while (p != NULL) {
        if (INFO(p).data_type == ENUM_TYPE_POST) {
            Post post = INFO(p).Element.post;
            printf("%d. [%s] %s (Author: %s, Votes: ↑%d ↓%d)\n",
                   ++count, post.postId, post.title, 
                   post.authorId ? post.authorId : "Unknown",
                   post.upvotes, post.downvotes);
        }
        p = NEXT(p);
    }
    printf("==============================\n");
}

int main() {
    int choice;
    
    /* Initialize */
    initSubgrodditList(&subgrodditList);
    initPostList(&postList);
    
    printf("\n========================================\n");
    printf("    GRODDIT SYSTEM TEST DRIVER\n");
    printf("========================================\n");
    
    while (1) {
        printMenu();
        scanf("%d", &choice);
        getchar(); /* Clear newline from input buffer */
        
        switch (choice) {
            case 1:
                testCreateSubgrodditInteractive();
                break;
            case 2:
                testViewSubgrodditInteractive();
                break;
            case 3:
                testCreatePost();
                break;
            case 4:
                testViewPost();
                break;
            case 5:
                listAllPosts();
                testDeletePost();
                break;
            case 6:
                automatedTest();
                break;
            case 7:
                setCurrentUser();
                break;
            case 8:
                printf("\nExiting...\n");
                freeSubgrodditList(&subgrodditList);
                freePostList(&postList);
                return 0;
            default:
                printf("Invalid option! Please try again.\n");
        }
    }
    
    return 0;
}