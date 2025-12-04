#include <stdio.h>
#include <stdlib.h>
#include "adt/adt-list-linier/list-linier.h"
#include "adt/adt-tree/adt-tree.h"
#include "utils/wordutils.h"

/*
gcc -o a src/driver/adt/adt-list-linier/driver-adt-list-linier-tree.c  src/adt/adt-list-linier/list-linier.c src/utils/mesin/mesinkata.c src/utils/mesin/mesinkarakter.c src/utils/string/stringConcat.c src/utils/string/stringOperation.c src/adt/adt-sederhana/post.c src/adt/adt-sederhana/comment.c src/adt/adt-sederhana/subgroddit.c src/adt/adt-sederhana/vote.c src/adt/adt-sederhana/social.c src/adt/adt-sederhana/user.c src/adt/adt-sederhana/datetime.c src/utils/stringutils.c src/adt/adt-tree/adt-tree.c -I src/header -g
*/

// Helper function to create test comments
Comment createTestComment(int id, char* content) {
    char postId[20], authorId[20];
    sprintf(postId, "post%d", id);
    sprintf(authorId, "user%d", id);
    
    return makeComment(id, postId, authorId, -1, content, 0, 0);
}

// Helper function to create test trees
Tree* createSampleTree1() {
    Tree* tree = createTreeFromComment(createTestComment(1, "Root Comment"));
    
    // Add children
    Comment child1 = createTestComment(2, "Child 1");
    Comment child2 = createTestComment(3, "Child 2");
    Comment grandchild = createTestComment(4, "Grandchild");
    
    addChildToTreeNode(tree, child1);
    addChildToTreeNode(tree, child2);
    
    // Add grandchild to first child
    addChildByParentContent(tree, "Child 1", grandchild);
    
    return tree;
}

Tree* createSampleTree2() {
    Tree* tree = createTreeFromComment(createTestComment(5, "Another Tree"));
    
    Comment child = createTestComment(6, "Only Child");
    addChildToTreeNode(tree, child);
    
    return tree;
}

void testBasicListOperations() {
    printf("=== Testing Basic List Operations ===\n");
    
    List list;
    CreateList(&list);
    
    // Test 1: Create empty list
    printf("Test 1 - Create empty list: ");
    if (isEmpty(list)) {
        printf("PASS\n");
    } else {
        printf("FAIL\n");
    }
    
    // Test 2: Insert integers
    printf("Test 2 - Insert integers: ");
    ElType intEl;
    intEl.data_type = ENUM_TYPE_INT;
    intEl.Element.num = 42;
    
    insertFirst(&list, intEl);
    intEl.Element.num = 100;
    insertLast(&list, intEl);
    
    if (length(list) == 2) {
        printf("PASS (length = %d)\n", length(list));
    } else {
        printf("FAIL (length = %d)\n", length(list));
    }
    
    // Test 3: Get element
    printf("Test 3 - Get element: ");
    ElType retrieved = getElmt(list, 0);
    if (retrieved.data_type == ENUM_TYPE_INT && retrieved.Element.num == 42) {
        printf("PASS\n");
    } else {
        printf("FAIL\n");
    }
    
    // Test 4: Set element
    printf("Test 4 - Set element: ");
    intEl.Element.num = 999;
    setElmt(&list, 1, intEl);
    retrieved = getElmt(list, 1);
    if (retrieved.Element.num == 999) {
        printf("PASS\n");
    } else {
        printf("FAIL\n");
    }
    
    // Clean up
    while (!isEmpty(list)) {
        ElType val;
        deleteFirst(&list, &val);
    }
    printf("\n");
}

void testTreeListOperations() {
    printf("=== Testing Tree List Operations ===\n");
    
    // Create some test trees
    Tree* tree1 = createSampleTree1();
    Tree* tree2 = createSampleTree2();
    Tree* tree3 = createSampleTree1();  // Same content as tree1, different object
    
    // Test 1: Create list of trees
    printf("Test 1 - Create list of trees: ");
    List treeList;
    CreateList(&treeList);
    
    ElType treeEl1, treeEl2, treeEl3;
    treeEl1.data_type = ENUM_TYPE_TREE_PTR;
    treeEl1.Element.treePtr = tree1;
    
    treeEl2.data_type = ENUM_TYPE_TREE_PTR;
    treeEl2.Element.treePtr = tree2;
    
    treeEl3.data_type = ENUM_TYPE_TREE_PTR;
    treeEl3.Element.treePtr = tree3;
    
    insertLast(&treeList, treeEl1);
    insertLast(&treeList, treeEl2);
    insertLast(&treeList, treeEl3);
    
    if (length(treeList) == 3) {
        printf("PASS (Added %d trees to list)\n", length(treeList));
    } else {
        printf("FAIL (Expected 3, got %d)\n", length(treeList));
    }
    
    // Test 2: Verify tree pointer storage
    printf("Test 2 - Verify tree pointer storage: ");
    ElType firstTree = getElmt(treeList, 0);
    if (firstTree.data_type == ENUM_TYPE_TREE_PTR && 
        firstTree.Element.treePtr == tree1) {
        printf("PASS (Pointer matches)\n");
    } else {
        printf("FAIL (Pointer mismatch)\n");
    }
    
    // Test 3: Test isSamePointerTree function
    printf("Test 3 - Test pointer equality: ");
    if (isSamePointerTree(tree1, tree1) && 
        !isSamePointerTree(tree1, tree2) &&
        !isSamePointerTree(tree1, tree3)) {
        printf("PASS\n");
    } else {
        printf("FAIL\n");
    }
    
    // Test 4: Test isSameContentTree function
    printf("Test 4 - Test content equality: ");
    if (isSameContentTree(tree1, tree3)) {
        printf("PASS (tree1 and tree3 have same content)\n");
    } else {
        printf("FAIL (tree1 and tree3 should have same content)\n");
    }
    
    if (!isSameContentTree(tree1, tree2)) {
        printf("PASS (tree1 and tree2 have different content)\n");
    } else {
        printf("FAIL (tree1 and tree2 should have different content)\n");
    }
    
    // Test 5: Test isEqualElType for trees
    printf("Test 5 - Test ElType equality for trees: ");
    ElType searchEl;
    searchEl.data_type = ENUM_TYPE_TREE_PTR;
    searchEl.Element.treePtr = tree2;
    
    int idx = indexOf(treeList, searchEl);
    if (idx == 1) {
        printf("PASS (Found tree2 at index %d)\n", idx);
    } else {
        printf("FAIL (Expected tree2 at index 1, got %d)\n", idx);
    }
    
    // Test 6: Test display with trees (visual check)
    printf("Test 6 - Display list with trees:\n");
    printf("Tree list contents: ");
    displayList(treeList);
    
    // Test 7: Test delete operations with trees
    printf("Test 7 - Delete tree from list: ");
    ElType deletedVal;
    deleteAt(&treeList, 1, &deletedVal);
    
    if (deletedVal.data_type == ENUM_TYPE_TREE_PTR && 
        deletedVal.Element.treePtr == tree2 &&
        length(treeList) == 2) {
        printf("PASS (Deleted tree2, list now has %d trees)\n", length(treeList));
    } else {
        printf("FAIL\n");
    }
    
    // IMPORTANT: Don't delete tree2 yet if it might be used elsewhere
    // In real code, you'd need memory management strategy
    
    printf("\n");
    
    // Cleanup (simplified - in real code you need proper ownership management)
    // deleteSubTree(tree1);
    // deleteSubTree(tree2);
    // deleteSubTree(tree3);
    
    // Clean up list
    while (!isEmpty(treeList)) {
        ElType val;
        deleteFirst(&treeList, &val);
    }
}

void testMixedTypeList() {
    printf("=== Testing Mixed Type List ===\n");
    
    List mixedList;
    CreateList(&mixedList);
    
    // Add an integer
    ElType intEl;
    intEl.data_type = ENUM_TYPE_INT;
    intEl.Element.num = 123;
    insertFirst(&mixedList, intEl);
    
    // Add a tree
    Tree* testTree = createTree("Test Tree Node");
    ElType treeEl;
    treeEl.data_type = ENUM_TYPE_TREE_PTR;
    treeEl.Element.treePtr = testTree;
    insertLast(&mixedList, treeEl);
    
    // Add a user
    ElType userEl;
    userEl.data_type = ENUM_TYPE_USER;
    userEl.Element.user = makeuser("U001", "testuser", "password", 0, getTimeNow());
    insertLast(&mixedList, userEl);
    
    printf("Mixed list length: %d\n", length(mixedList));
    printf("Mixed list contents:\n");
    displayList(mixedList);
    
    // Test type-specific retrieval
    printf("\nType-specific retrieval:\n");
    for (int i = 0; i < length(mixedList); i++) {
        ElType element = getElmt(mixedList, i);
        printf("Element %d: type = ", i);
        
        switch (element.data_type) {
            case ENUM_TYPE_INT:
                printf("INT, value = %d\n", element.Element.num);
                break;
            case ENUM_TYPE_TREE_PTR:
                printf("TREE, root content = \"%s\"\n", element.Element.treePtr->data.content);
                break;
            case ENUM_TYPE_USER:
                printf("USER, username = %s\n", element.Element.user.username);
                break;
            default:
                printf("UNKNOWN\n");
        }
    }
    
    // Cleanup
    while (!isEmpty(mixedList)) {
        ElType val;
        deleteFirst(&mixedList, &val);
        // Note: In real code, you'd need to free tree/user data appropriately
    }
    
    deleteSubTree(testTree);
    printf("\n");
}

void testEdgeCases() {
    printf("=== Testing Edge Cases ===\n");
    
    List list;
    CreateList(&list);
    
    // Test 1: Index out of bounds
    printf("Test 1 - Get element from empty list: ");
    // This will crash if not handled properly in getElmt
    // You might want to add error checking in getElmt
    printf("Manual check required\n");
    
    // Test 2: Insert at invalid index
    printf("Test 2 - Insert at negative index: ");
    ElType el;
    el.data_type = ENUM_TYPE_INT;
    el.Element.num = 999;
    
    // insertAt doesn't check for negative indices
    insertAt(&list, el, -1);  // Would cause issues
    printf("Manual check required\n");
    
    // Test 3: Tree pointer NULL handling
    printf("Test 3 - NULL tree pointer in list: ");
    el.data_type = ENUM_TYPE_TREE_PTR;
    el.Element.treePtr = NULL;
    insertFirst(&list, el);
    
    ElType retrieved = getElmt(list, 0);
    if (retrieved.data_type == ENUM_TYPE_TREE_PTR && 
        retrieved.Element.treePtr == NULL) {
        printf("PASS (NULL tree pointer stored and retrieved)\n");
    } else {
        printf("FAIL\n");
    }
    
    // Test equality with NULL
    if (isSamePointerTree(NULL, NULL) && 
        !isSamePointerTree(NULL, createTree("test"))) {
        printf("PASS (NULL pointer equality works)\n");
    } else {
        printf("FAIL (NULL pointer equality issue)\n");
    }
    
    // Cleanup
    while (!isEmpty(list)) {
        ElType val;
        deleteFirst(&list, &val);
    }
    
    printf("\n");
}

void testMemoryManagement() {
    printf("=== Testing Memory Management ===\n");
    
    // Test 1: Tree ownership demonstration
    printf("Test 1 - Tree ownership:\n");
    
    // Create a tree
    Tree* sharedTree = createSampleTree1();
    
    // Two lists referencing the same tree
    List list1, list2;
    CreateList(&list1);
    CreateList(&list2);
    
    ElType treeEl;
    treeEl.data_type = ENUM_TYPE_TREE_PTR;
    treeEl.Element.treePtr = sharedTree;
    
    insertFirst(&list1, treeEl);
    insertFirst(&list2, treeEl);  // Same pointer!
    
    printf("  Tree added to 2 lists. Same pointer? %s\n",
           getElmt(list1, 0).Element.treePtr == getElmt(list2, 0).Element.treePtr ? 
           "YES" : "NO");
    
    // Modify tree through one reference
    Comment newData = createTestComment(99, "Modified!");
    setTreeData(sharedTree, newData);
    
    printf("  Tree modified. Both lists see change? %s\n",
           myStrCmp(getElmt(list1, 0).Element.treePtr->data.content, "Modified!") == 0 &&
           myStrCmp(getElmt(list2, 0).Element.treePtr->data.content, "Modified!") == 0 ?
           "YES" : "NO");
    
    // Cleanup - IMPORTANT: Who owns the tree?
    // In this case, we own it here in test function
    while (!isEmpty(list1)) {
        ElType val;
        deleteFirst(&list1, &val);
        // Don't delete tree here - list only has pointer
    }
    
    while (!isEmpty(list2)) {
        ElType val;
        deleteFirst(&list2, &val);
    }
    
    // Now we can safely delete the tree
    deleteSubTree(sharedTree);
    printf("  Tree deleted after lists cleared.\n");
    
    printf("\n");
}

void runAllTests() {
    printf("========================================\n");
    printf("    Testing List-Linier Implementation  \n");
    printf("========================================\n\n");
    
    testBasicListOperations();
    testTreeListOperations();
    testMixedTypeList();
    testEdgeCases();
    testMemoryManagement();
    
    printf("========================================\n");
    printf("            All Tests Complete          \n");
    printf("========================================\n");
}

int main() {
    runAllTests();
    return 0;
}