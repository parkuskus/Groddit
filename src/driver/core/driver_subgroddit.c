#include "main.h"


// TEST THIS BY REPLACING MAIN.C YAAAA, LANGSUNG MAKE RUN

// Helper function to print test results
void printTestResult(const char *testName, int passed) {
    if (passed) {
        printf("%s - PASSED\n", testName);
    } else {
        printf("%s - FAILED\n", testName);
    }
}

// Helper function to create a test user
User createTestUser(const char *userId, const char *username, const char *password) {
    DateTime dt = {0};
    dt.tm_mday = 1;
    dt.tm_mon = 0;
    dt.tm_year = 125; // 2025
    dt.tm_hour = 0;
    dt.tm_min = 0;
    dt.tm_sec = 0;
    dt.tm_wday = 0;
    dt.tm_yday = 0;
    dt.tm_isdst = -1;
    return makeuser((char *)userId, (char *)username, (char *)password, 0, dt);
}

// Helper function to create a test post
Post createTestPost(const char *postId, const char *subgrodditId, const char *authorId, 
                    const char *title, const char *content,
                    int day, int month, int year, int hour, int minute, int second,
                    int upvotes, int downvotes) {
    DateTime dt = {0};
    dt.tm_mday = day;
    dt.tm_mon = month - 1;
    dt.tm_year = year - 1900;
    dt.tm_hour = hour;
    dt.tm_min = minute;
    dt.tm_sec = second;
    dt.tm_wday = 0;
    dt.tm_yday = 0;
    dt.tm_isdst = -1;
    return makePost((char *)postId, (char *)subgrodditId, (char *)authorId, 
                   (char *)title, (char *)content, dt, upvotes, downvotes);
}

void testInitSubgrodditList() {
    printf("\nTest 1: Initialize Subgroddit List\n");
    SubgrodditList sl;
    initSubgrodditList(&sl);
    
    int passed = isEmpty(sl.subgrodditList);
    printTestResult("initSubgrodditList creates empty list", passed);
}

void testCreateSubgroddit() {
    printf("\nTest 2: Create Subgroddit\n");
    SubgrodditList sl;
    initSubgrodditList(&sl);
    
    // Test creating valid subgroddit
    printf("\nCreating valid subgroddit 'r/programming':\n");
    createSubgroddit(&sl, "r/programming");
    int passed1 = !isEmpty(sl.subgrodditList) && length(sl.subgrodditList) == 1;
    printTestResult("Create valid subgroddit r/programming", passed1);
    
    // Test creating duplicate subgroddit
    printf("\nCreating duplicate subgroddit 'r/programming':\n");
    int lengthBefore = length(sl.subgrodditList);
    createSubgroddit(&sl, "r/programming");
    int passed2 = (length(sl.subgrodditList) == lengthBefore);
    printTestResult("Reject duplicate subgroddit", passed2);
    
    // Test creating subgroddit with invalid name
    printf("\nCreating invalid subgroddit 'programming' (missing r/):\n");
    lengthBefore = length(sl.subgrodditList);
    createSubgroddit(&sl, "programming");
    int passed3 = (length(sl.subgrodditList) == lengthBefore);
    printTestResult("Reject invalid subgroddit name", passed3);
    
    // Test creating another valid subgroddit
    printf("\nCreating valid subgroddit 'r/science':\n");
    createSubgroddit(&sl, "r/science");
    int passed4 = length(sl.subgrodditList) == 2;
    printTestResult("Create second valid subgroddit r/science", passed4);
    
    // Test creating subgroddit with underscore
    printf("\nCreating valid subgroddit 'r/data_science':\n");
    createSubgroddit(&sl, "r/data_science");
    int passed5 = length(sl.subgrodditList) == 3;
    printTestResult("Create subgroddit with underscore", passed5);
    
    freeSubgrodditList(&sl);
}

void testFindSubgrodditByName() {
    printf("\nTest 3: Find Subgroddit by Name\n");
    SubgrodditList sl;
    initSubgrodditList(&sl);
    
    createSubgroddit(&sl, "r/programming");
    createSubgroddit(&sl, "r/science");
    createSubgroddit(&sl, "r/gaming");
    
    // Test finding existing subgroddit
    int idx1 = findSubgrodditByName(&sl, "r/programming");
    printTestResult("Find existing subgroddit 'r/programming'", idx1 == 0);
    
    int idx2 = findSubgrodditByName(&sl, "r/science");
    printTestResult("Find existing subgroddit 'r/science'", idx2 == 1);
    
    int idx3 = findSubgrodditByName(&sl, "r/gaming");
    printTestResult("Find existing subgroddit 'r/gaming'", idx3 == 2);
    
    // Test finding non-existing subgroddit
    int idx4 = findSubgrodditByName(&sl, "r/nonexistent");
    printTestResult("Return -1 for non-existing subgroddit", idx4 == -1);
    
    // Test case insensitive search
    int idx5 = findSubgrodditByName(&sl, "r/PROGRAMMING");
    printTestResult("Case-insensitive search works", idx5 == 0);
    
    freeSubgrodditList(&sl);
}

void testFindSubgrodditById() {
    printf("\nTest 4: Find Subgroddit by ID\n");
    SubgrodditList sl;
    initSubgrodditList(&sl);
    
    createSubgroddit(&sl, "r/programming");
    createSubgroddit(&sl, "r/science");
    
    // Test finding by valid ID
    int idx1 = findSubgrodditById(&sl, "S001");
    printTestResult("Find subgroddit by ID 'S001'", idx1 == 0);
    
    int idx2 = findSubgrodditById(&sl, "S002");
    printTestResult("Find subgroddit by ID 'S002'", idx2 == 1);
    
    // Test finding by invalid ID
    int idx3 = findSubgrodditById(&sl, "S999");
    printTestResult("Return -1 for non-existing ID", idx3 == -1);
    
    freeSubgrodditList(&sl);
}

void testGetSubgrodditAt() {
    printf("\n=== Test 5: Get Subgroddit At Index ===\n");
    SubgrodditList sl;
    initSubgrodditList(&sl);
    
    createSubgroddit(&sl, "r/programming");
    createSubgroddit(&sl, "r/science");
    
    // Test getting valid index
    Subgroddit *sub1 = getSubgrodditAt(sl.subgrodditList, 0);
    if (sub1 == NULL) {
        printf("✗ sub1 is NULL - FAILED\n");
        printTestResult("Get subgroddit at index 0", 0);
    } else if (sub1->name == NULL) {
        printf("✗ sub1->name is NULL - FAILED\n");
        printTestResult("Get subgroddit at index 0", 0);
    } else {
        printf("✓ sub1 found, name: %s\n", sub1->name);
        int passed1 = (myStrCaseCmp(sub1->name, "r/programming") == 0);
        printTestResult("Get subgroddit at index 0", passed1);
    }
    
    Subgroddit *sub2 = getSubgrodditAt(sl.subgrodditList, 1);
    if (sub2 == NULL) {
        printf("✗ sub2 is NULL - FAILED\n");
        printTestResult("Get subgroddit at index 1", 0);
    } else if (sub2->name == NULL) {
        printf("✗ sub2->name is NULL - FAILED\n");
        printTestResult("Get subgroddit at index 1", 0);
    } else {
        printf("✓ sub2 found, name: %s\n", sub2->name);
        int passed2 = (myStrCaseCmp(sub2->name, "r/science") == 0);
        printTestResult("Get subgroddit at index 1", passed2);
    }
    
    // Test getting invalid index
    Subgroddit *sub3 = getSubgrodditAt(sl.subgrodditList, 999);
    printTestResult("Return NULL for invalid index", sub3 == NULL);
    
    // Test getting negative index
    Subgroddit *sub4 = getSubgrodditAt(sl.subgrodditList, -1);
    printTestResult("Return NULL for negative index", sub4 == NULL);
    
    freeSubgrodditList(&sl);
}

void testViewSubgroddit() {
    printf("\nTest 6: View Subgroddit\n");
    
    // Initialize all required lists
    SubgrodditList sl;
    PostList pl;
    UserList ul;
    
    initSubgrodditList(&sl);
    pl.postList = NULL;
    CreateList(&pl.postList);
    ul.userList = NULL;
    CreateList(&ul.userList);
    
    // Create test data
    createSubgroddit(&sl, "r/programming");
    createSubgroddit(&sl, "r/science");
    
    // Add users
    User user1 = createTestUser("U001", "alice", "pass123");
    User user2 = createTestUser("U002", "bob", "pass456");
    ElType userEl1, userEl2;
    userEl1.data_type = ENUM_TYPE_USER;
    userEl1.Element.user = user1;
    userEl2.data_type = ENUM_TYPE_USER;
    userEl2.Element.user = user2;
    insertLast(&ul.userList, userEl1);
    insertLast(&ul.userList, userEl2);
    
    // Add posts to r/programming
    Post post1 = createTestPost("P001", "S001", "USER001", "Learn C Programming", 
                                "Great tutorial", 1, 12, 2025, 10, 30, 0, 10, 2);
    Post post2 = createTestPost("P002", "S001", "USER002", "Python vs C", 
                                "Which is better?", 2, 12, 2025, 14, 15, 0, 5, 1);
    Post post3 = createTestPost("P003", "S001", "USER001", "Debugging Tips", 
                                "Useful tricks", 3, 12, 2025, 9, 0, 0, 15, 3);
    
    // Add a post to r/science
    Post post4 = createTestPost("P004", "S002", "U002", "Quantum Physics", 
                                "Interesting topic", 4, 12, 2025, 16, 45, 0, 20, 5);
    
    ElType postEl1, postEl2, postEl3, postEl4;
    postEl1.data_type = ENUM_TYPE_POST;
    postEl1.Element.post = post1;
    postEl2.data_type = ENUM_TYPE_POST;
    postEl2.Element.post = post2;
    postEl3.data_type = ENUM_TYPE_POST;
    postEl3.Element.post = post3;
    postEl4.data_type = ENUM_TYPE_POST;
    postEl4.Element.post = post4;
    
    insertLast(&pl.postList, postEl1);
    insertLast(&pl.postList, postEl2);
    insertLast(&pl.postList, postEl3);
    insertLast(&pl.postList, postEl4);
    
    // Test viewing non-existent subgroddit
    printf("\nTrying to view non-existent subgroddit:\n");
    viewSubgroddit(&sl, &pl, &ul, "r/nonexistent", "HOT", "DECR");
    
    // Test viewing with invalid mode
    printf("\nTrying to view with invalid mode:\n");
    viewSubgroddit(&sl, &pl, &ul, "r/programming", "INVALID", "DECR");
    
    // Test viewing with invalid order
    printf("\nTrying to view with invalid order:\n");
    viewSubgroddit(&sl, &pl, &ul, "r/programming", "HOT", "INVALID");
    
    // Test viewing r/programming sorted by HOT (DECR)
    printf("\nViewing r/programming sorted by HOT (DECR - highest score first):\n");
    viewSubgroddit(&sl, &pl, &ul, "r/programming", "HOT", "DECR");
    
    // Test viewing r/programming sorted by HOT (INCR)
    printf("\nViewing r/programming sorted by HOT (INCR - lowest score first):\n");
    viewSubgroddit(&sl, &pl, &ul, "r/programming", "HOT", "INCR");
    
    // Test viewing r/programming sorted by NEW (DECR)
    printf("\nViewing r/programming sorted by NEW (DECR - newest first):\n");
    viewSubgroddit(&sl, &pl, &ul, "r/programming", "NEW", "DECR");
    
    // Test viewing r/programming sorted by NEW (INCR)
    printf("\nViewing r/programming sorted by NEW (INCR - oldest first):\n");
    viewSubgroddit(&sl, &pl, &ul, "r/programming", "NEW", "INCR");
    
    // Test viewing r/science
    printf("\nViewing r/science:\n");
    viewSubgroddit(&sl, &pl, &ul, "r/science", "HOT", "DECR");
    
    // Test viewing empty subgroddit
    createSubgroddit(&sl, "r/empty");
    printf("\nViewing empty subgroddit r/empty:\n");
    viewSubgroddit(&sl, &pl, &ul, "r/empty", "HOT", "DECR");
    
    // Cleanup
    freeSubgrodditList(&sl);
    
    // Free posts
    Address p = FIRST(pl.postList);
    while (p != NULL) {
        Address next = NEXT(p);
        if (INFO(p).data_type == ENUM_TYPE_POST) {
            freePost(INFO(p).Element.post);
        }
        free(p);
        p = next;
    }
    
    // Free users
    p = FIRST(ul.userList);
    while (p != NULL) {
        Address next = NEXT(p);
        if (INFO(p).data_type == ENUM_TYPE_USER) {
            freeUser(INFO(p).Element.user);
        }
        free(p);
        p = next;
    }
}

void testSubgrodditIntegration() {
    printf("\n=== Test 7: Integration Test ===\n");
    
    SubgrodditList sl;
    initSubgrodditList(&sl);
    
    // Create multiple subgroddits
    printf("\nCreating multiple subgroddits:\n");
    createSubgroddit(&sl, "r/programming");
    createSubgroddit(&sl, "r/science");
    createSubgroddit(&sl, "r/gaming");
    createSubgroddit(&sl, "r/technology");
    createSubgroddit(&sl, "r/artificial_intelligence");
    
    printf("\nTotal subgroddits created: %d\n", length(sl.subgrodditList));
    printTestResult("Create 5 subgroddits", length(sl.subgrodditList) == 5);
    
    // Test all subgroddits can be found
    printf("\nVerifying all subgroddits can be found:\n");
    int allFound = 1;
    allFound &= (findSubgrodditByName(&sl, "r/programming") != -1);
    allFound &= (findSubgrodditByName(&sl, "r/science") != -1);
    allFound &= (findSubgrodditByName(&sl, "r/gaming") != -1);
    allFound &= (findSubgrodditByName(&sl, "r/technology") != -1);
    allFound &= (findSubgrodditByName(&sl, "r/artificial_intelligence") != -1);
    printTestResult("All subgroddits can be found", allFound);
    
    // Test IDs are sequential
    printf("\nVerifying sequential IDs:\n");
    int sequentialIds = 1;
    sequentialIds &= (findSubgrodditById(&sl, "S001") == 0);
    sequentialIds &= (findSubgrodditById(&sl, "S002") == 1);
    sequentialIds &= (findSubgrodditById(&sl, "S003") == 2);
    sequentialIds &= (findSubgrodditById(&sl, "S004") == 3);
    sequentialIds &= (findSubgrodditById(&sl, "S005") == 4);
    printTestResult("IDs are generated sequentially", sequentialIds);
    
    freeSubgrodditList(&sl);
}

// int main() {
//     printf("\n=====TEST: fitur-subgroddit.c & fitur-post.c====\n\n");
    
//     testInitSubgrodditList();
//     testCreateSubgroddit();
//     testFindSubgrodditByName();
//     testFindSubgrodditById();
//     // testGetSubgrodditAt();
//     testViewSubgroddit();
//     testSubgrodditIntegration();
    
//     printf("\n=====ALL TESTS COMPLETED=====\n");
    
//     return 0;
// }
