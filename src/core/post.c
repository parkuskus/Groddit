#include "core/post.h"
#include "core/comment-reply.h"
#include "core/subgroddit.h"
#include "core/profil.h"
#include "core/database.h"
#include "core/ascii.h"

// Fungsi/Prosedur yang perlu diimplementasi:
/*
    1. Create POST
    Validasi:
        a. Apakah subgroddit ada? --> bisa dilihat di fitur-subgroddit.h
        b. Judul
        c. Konten
        d. Id

    2. View Post
    Validasi:
        a. Apakah post ada? --> findPostById, findPostBySubgrodditId (kategori)
        b. Jika ada tampilkan: SUBGRODDIT, judul, author, waktu, konten, vote, dan komentar

    3. Delete Post
    Validasi:
        a. Cek apakah post ada?
        b. Cek author
        c. Tampilkan pesan
*/

// TO DO: Define maksimum kata yang dapat dimasukkan buat per kategori

// Inisialisasi
char *stringInput;
FILE *fileInput;

void initPostList(PostList *pl)
{
    CreateList(&(pl->postList));
}

void freePostList(PostList *pl)
{
    Address p = FIRST(pl->postList);
    Address temp;

    while (p != NULL)
    {
        if (INFO(p).data_type == ENUM_TYPE_POST)
        {
            freePost((INFO(p).Element.post));
        }
        temp = p;
        p = NEXT(p);
        free(temp);
    }

    FIRST(pl->postList) = NULL;
}

// ==================== Fungsi Sementara untuk Input

int scanConsole(char *content, int maxLength, int *out)
{
    if (content == NULL)
    {
        return 0;
    }
    int x = 0;
    content[0] = '\0';
    STARTWORD(USER_INPUT, NULL, NULL);
    while (!EndWord && x < maxLength)
    {
        char temp[NMax + 1];
        wordToString(&currentWord, temp, sizeof(temp));
        concatString(content, temp);
        x++;
        ADVWORD();
        if (!EndWord && x < maxLength)
        {
            concatString(content, " ");
        }
    }
    /* Only fail if there are still words left after reading up to maxLength.
       If EndWord is true and x == maxLength, that's acceptable (exactly maxLength words). */
    if (!EndWord)
    {
        printf("Telah mencapai maksimum kata. Silakan masukan dibawah %d kata.\n", maxLength);
        return 0;
    }
    *out = x;
    return 1;
}

int scanConsoleLower(char *content, int maxLength, int *out)
{
    if (content == NULL)
    {
        return 0;
    }

    int x = 0;
    content[0] = '\0';
    STARTWORD(USER_INPUT, NULL, NULL);

    while (!EndWord && x < maxLength)
    {
        char temp[NMax + 1];
        wordToString(&currentWord, temp, sizeof(temp));
        toLowerStr(temp);
        concatString(content, temp);
        x++;
        ADVWORD();
        if (!EndWord && x < maxLength)
        {
            concatString(content, " ");
        }
    }

    /* Only fail if there are still words left after reading up to maxLength.
       If EndWord is true and x == maxLength, that's acceptable (exactly maxLength words). */
    if (!EndWord)
    {
        printf("Telah mencapai maksimum kata. Silakan masukan dibawah %d kata.\n", maxLength);
        return 0;
    }

    *out = x;
    return 1;
}

// Search
int findPostById(PostList *s, char *id)
{
    if (isEmpty(s->postList))
    {
        return -1;
    }

    Address p = FIRST(s->postList);
    int idx = 0;

    while (p != NULL)
    {
        if (INFO(p).data_type == ENUM_TYPE_POST)
        {
            Post s = INFO(p).Element.post;
            if (myStrCaseCmp(s.postId, id) == 0)
            {
                return idx;
            }
        }
        p = NEXT(p);
        idx++;
    }

    return -1;
}

int findPostBySubgrodditId(PostList *s, char *subgrodditId)
{
    if (isEmpty(s->postList))
    {
        return -1;
    }

    Address p = FIRST(s->postList);
    int idx = 0;

    while (p != NULL)
    {
        if (INFO(p).data_type == ENUM_TYPE_POST)
        {
            Post s = INFO(p).Element.post;
            if (myStrCaseCmp(s.subgrodditId, subgrodditId) == 0)
            {
                return idx;
            }
        }
        p = NEXT(p);
        idx++;
    }

    return -1;
}

Post *getPostAt(List l, int idx)
{
    if (isEmpty(l) || idx < 0)
    {
        return NULL;
    }

    Address p = FIRST(l);
    int i = 0;

    while (p != NULL && i < idx)
    {
        p = NEXT(p);
        i++;
    }

    if (p != NULL && INFO(p).data_type == ENUM_TYPE_POST)
    {
        return &(INFO(p).Element.post);
    }

    return NULL;
}

// ==================== Implementasi fitur

// Create

void createPost(SubgrodditList *s, PostList *pl)
{
    char subgrodditName[MAX_LENGTH_SUBGRODDIT];
    char content[MAX_LENGTH_CONTENT];
    char title[MAX_LENGTH_TITLE];
    printf("Masukkan nama Subgroddit:\n");
    printf(">> ");
    int out = 0;
    int a = scanConsoleLower(subgrodditName, MAX_LENGTH_SUBGRODDIT, &out);
    /* scanConsoleLower returns 1 on success, 0 on failure */
    if (!a)
    {
        printf("Silakan coba lagi.\n");
        return;
    }
    /* Expect exactly one word for subgroddit name */
    if (out != 1)
    {
        printf("Terdapat lebih dari satu kata, silakan coba lagi.\n");
        return;
    }

    /* Use the correctly read variable and check for -1 (not found) */
    if (findSubgrodditByName(s, subgrodditName) == -1)
    {
        printf("Subgroddit %s belum ditemukan!\n", subgrodditName);
        printf("Gunakan perintah CREATE_SUBGRODDIT terlebih dahulu untuk membuatnya.\n");
        return;
    }

    /* normalize subgroddit name: strip trailing semicolon if user types it
       (manual length computation to avoid using <string.h>) */
    int slen = 0;
    while (subgrodditName[slen] != '\0')
    {
        slen++;
    }
    if (slen > 0 && subgrodditName[slen - 1] == ';')
    {
        subgrodditName[slen - 1] = '\0';
    }

    char id[20];
    sprintf(id, "P%03d", length(pl->postList) + 1);

    int idx = findSubgrodditByName(s, subgrodditName);
    Subgroddit *sgi = getSubgrodditAt(s->subgrodditList, idx);

    if (sgi == NULL)
    {
        printf("Error: Tidak dapat mengakses Subgroddit %s.\n", subgrodditName);
        return;
    }

    /* Pastikan judul dan konten berhasil dibaca */
    int ok;
    printf("Masukkan judul post:\n");
    printf(">> ");
    ok = scanConsole(title, MAX_LENGTH_TITLE, &out);
    if (!ok)
    {
        printf("Gagal membaca judul. Silakan coba lagi.\n");
        return;
    }

    printf("Masukkan konten post:\n");
    printf(">> ");
    out = 0;
    ok = scanConsole(content, MAX_LENGTH_CONTENT, &out);
    if (!ok)
    {
        printf("Gagal membaca konten. Silakan coba lagi.\n");
        return;
    }

    /* Gunakan user yang sedang login sebagai authorId; jangan lewatkan NULL */
    char *authorId = NULL;
    if (DB_SESSION.isLoggedIn && DB_SESSION.LoggedUser.userId != NULL)
    {
        authorId = DB_SESSION.LoggedUser.userId;
    }
    else
    {
        /* Untuk keamanan, set string kosong jika tidak ada user */
        authorId = "";
    }

    /* Implementasi makePost dan insertLast */
    Post newPost = makePost(id, sgi->subgrodditId, authorId, title, content, getTimeNow(), 0, 0);
    ElType el;
    el.data_type = ENUM_TYPE_POST;
    el.Element.post = newPost;
    insertLast(&(pl->postList), el);
    printf(" Post berhasil dibuat dengan ID: " BOLD CYAN "%s" RESET " di Subgroddit " BOLD MAGENTA "%s" RESET "!\n", id, sgi->name);
}

// View

void printSeparator()
{
    printf("=================================\n");
}

static const char *lookupUsernameById(const char *userId)
{
    if (userId == NULL)
        return "Unknown";
    List p = DB_USERS.userList;
    while (p != NULL)
    {
        if (p->info.data_type == ENUM_TYPE_USER)
        {
            if (p->info.Element.user.userId != NULL && strcmp(p->info.Element.user.userId, userId) == 0)
                return p->info.Element.user.username;
        }
        p = NEXT(p);
    }
    return "Unknown";
}

void printCommentTree(Tree *node, int level, const char *prefix, int *topIndex)
{
    if (node == NULL)
        return;

    // If this is a dummy root (commentId == 0), print its children as top-level comments
    if (node->data.commentId == 0)
    {
        for (int i = 0; i < node->numChildren; i++)
        {
            printCommentTree(node->children[i], 0, "", topIndex);
        }
        return;
    }

    Comment c = node->data;

    const char *username = lookupUsernameById(c.authorId);

    // Treat comments with parentCommentId == -1 as top-level parent comments
    int effectiveLevel = (c.parentCommentId == -1) ? 0 : level;

    if (effectiveLevel == 0)
    {
        // top-level numbering is sequential (1., 2., ...)
        if (topIndex != NULL)
        {
            printf(BOLD YELLOW "%d." RESET " " DIM "[%d]" RESET " " BOLD CYAN "(%s)" RESET " %s\n", *topIndex, c.commentId, username, c.content);
            (*topIndex)++;
        }
        else
        {
            printf(DIM "[%d]" RESET " " BOLD CYAN "(%s)" RESET " %s\n", c.commentId, username, c.content);
        }
    }
    else
    {
        printf("%s" DIM "└──" RESET " " DIM "[%d]" RESET " " BOLD CYAN "(%s)" RESET " %s\n", prefix, c.commentId, username, c.content);
    }

    // print votes line
    printf("%s    " BOLD GREEN "↑ %d" RESET "  " BOLD RED "↓ %d" RESET "\n", effectiveLevel > 0 ? prefix : "", c.upvotes, c.downvotes);

    for (int i = 0; i < node->numChildren; i++)
    {
        char newPrefix[256];
        if (level == 0)
        {
            snprintf(newPrefix, sizeof(newPrefix), "   ");
        }
        else
        {
            snprintf(newPrefix, sizeof(newPrefix), "%s    ", prefix);
        }
        printCommentTree(node->children[i], level + 1, newPrefix, topIndex);
    }
}

void viewPost(SubgrodditList *sl, PostList *pl, UserList *ul, List commentTreeList, char *postid)
{
    int idx = findPostById(pl, postid);
    if (idx == -1)
    {
        printf("Post dengan ID %s tidak ditemukan\n", postid);
        return;
    }

    Post *p = getPostAt(pl->postList, idx);
    if (p == NULL)
    {
        printf("Post dengan ID %s tidak ditemukan\n", postid);
        return;
    }

    int sgIdx = findSubgrodditById(sl, p->subgrodditId);
    Subgroddit *sg = getSubgrodditAt(sl->subgrodditList, sgIdx);

    char timeBuffer[100];
    strftime(timeBuffer, sizeof(timeBuffer), "%Y-%m-%d %H:%M:%S", &(p->createdAt));

    printSeparator();
    printf(BOLD MAGENTA "[%s]" RESET " " BOLD WHITE "%s" RESET "\n", sg->name, p->title);
    printf(DIM "oleh: " RESET BOLD CYAN "%s" RESET DIM " (%s)" RESET "\n", p->authorId ? getUsernameById(*ul, p->authorId) : "Unknown", timeBuffer);

    printSeparator();

    printf("\n%s\n\n", p->content);

    printf(BOLD GREEN "↑ %d" RESET "   " BOLD RED "↓ %d" RESET "\n\n", p->upvotes, p->downvotes);

    printf(BOLD YELLOW "Komentar:" RESET "\n");

    boolean hasComments = false;
    List q = commentTreeList;
    int topIndex = 1; // sequential numbering for top-level comments
    while (q != NULL)
    {
        if (q->info.data_type == ENUM_TYPE_TREE_PTR && q->info.Element.treePtr != NULL)
        {
            Tree *root = q->info.Element.treePtr;

            // If the root is a dummy root (commentId == 0), its children are
            // top-level comments for the post. Otherwise, the root itself may
            // represent a top-level comment for a post and should be printed.
            if (root->data.commentId == 0)
            {
                for (int i = 0; i < root->numChildren; ++i)
                {
                    Tree *child = root->children[i];
                    if (child != NULL && child->data.postId != NULL && myStrCaseCmp(child->data.postId, postid) == 0)
                    {
                        printCommentTree(child, 0, "", &topIndex);
                        hasComments = true;
                    }
                }
            }
            else if (root->data.postId != NULL && myStrCaseCmp(root->data.postId, postid) == 0)
            {
                // root itself is a comment node belonging to this post
                printCommentTree(root, 0, "", &topIndex);
                hasComments = true;
            }
            else
            {
                // Safety: in case a tree with different root contains child
                // nodes for this post, iterate children as fallback.
                for (int i = 0; i < root->numChildren; ++i)
                {
                    Tree *child = root->children[i];
                    if (child != NULL && child->data.postId != NULL && myStrCaseCmp(child->data.postId, postid) == 0)
                    {
                        printCommentTree(child, 0, "", &topIndex);
                        hasComments = true;
                    }
                }
            }
        }
        q = NEXT(q);
    }

    if (!hasComments)
    {
        printf("Belum ada komentar.\n");
    }

    printSeparator();
}

// Delete: Ganti fungsi setelah komentar telah diinisialisasi, buat verifikasi juga

void deletePost(PostList *pl, char *currentUserId, List *commentTreeList)
{
    if (isEmpty(pl->postList))
    {
        printf("Belum ada post yang dapat dihapus.\n");
        return;
    }

    char id[50];
    int out = 0;

    printf("Masukkan ID Post yang akan dihapus:\n>> ");
    scanConsole(id, 10, &out);

    if (out == 0)
    {
        printf("ID post tidak boleh kosong.\n");
        return;
    }
    if (out > 1)
    {
        printf("Itu bukanlah ID Post.\nGunakan ID yang benar!\n");
        return;
    }
    if (myStrNCmp(id, "P", 1) != 0)
    {
        printf("Itu bukanlah ID Post.\nGunakan ID yang benar dengan format [PXXX]!\n");
        return;
    }

    int idx = findPostById(pl, id);
    if (idx == -1)
    {
        printf("Post [%s] tidak ditemukan!\n", id);
        printf("Anda tidak bisa menghapus fakta bahwa dia tidak dengan mu </3!!\n");
        return;
    }

    Post *p = getPostAt(pl->postList, findPostById(pl, id));
    if (p == NULL)
    {
        printf("Error: Tidak dapat mengakses post.\n");
        return;
    }

    if (currentUserId == NULL || p->authorId == NULL || myStrCaseCmp(p->authorId, currentUserId) != 0)
    {
        printf("Anda bukan pembuat post [%s]!\n", id);
        printf("Hanya pembuat post yang dapat menghapus postingan ini.\n");
        return;
    }

    char confirmation[10];
    printf("Apakah Anda yakin ingin menghapus post [%s] \"%s\"? (Y/N)\n", id, p->title);
    printf(">> ");
    scanConsole(confirmation, 1, &out);

    if (out == 0 || (confirmation[0] != 'Y' && confirmation[0] != 'y'))
    {
        printf("Penghapusan dibatalkan.\n");
        return;
    }

    Address postAddress = FIRST(pl->postList);
    Address prev = NULL;
    int currIndex = 0;

    while (postAddress != NULL && currIndex < idx)
    {
        prev = postAddress;
        postAddress = NEXT(postAddress);
        currIndex++;
    }

    if (postAddress != NULL && INFO(postAddress).data_type == ENUM_TYPE_POST)
    {
        if (commentTreeList != NULL)
        {
            deleteCommentsByPostId(id, commentTreeList);
        }

        freePost(INFO(postAddress).Element.post);

        if (prev == NULL)
        {
            FIRST(pl->postList) = NEXT(postAddress);
        }
        else
        {
            NEXT(prev) = NEXT(postAddress);
        }

        free(postAddress);

        printf("Post " BOLD CYAN "[%s]" RESET " dan seluruh komentar terkait berhasil dihapus.\n", id);
    }
    else
    {
        printf("Error: Tidak dapat menghapus post.\n");
    }
}

// Abstraksi dari deletePost hehe, nanti lihat lagi
void deletePostById(PostList *pl, char *postId, char *currentUserId, List *commentTreeList, boolean skipConfirmation)
{
    int idx = findPostById(pl, postId);

    if (idx == -1)
    {
        printf("Post dengan ID %s tidak ditemukan.\n", postId);
        return;
    }

    Post *p = getPostAt(pl->postList, idx);
    if (p == NULL)
    {
        printf("Error: Post tidak dapat diakses.\n");
        return;
    }

    if (myStrCmp(p->authorId, currentUserId) != 0)
    {
        printf("Anda tidak memiliki izin untuk menghapus post ini.\n");
        return;
    }

    if (!skipConfirmation)
    {
        char confirmation[10];
        int out = 0;
        printf("Apakah Anda yakin ingin menghapus post [%s]? (Y/N): \n", postId);
        printf(">> ");
        if (!scanConsole(confirmation, 1, &out) || out == 0)
        {
            printf("Penghapusan dibatalkan.\n");
            return;
        }
        if (confirmation[0] != 'Y' && confirmation[0] != 'y')
        {
            printf("Penghapusan dibatalkan.\n");
            return;
        }
    }

    Address postAddress = FIRST(pl->postList);
    Address prev = NULL;
    int currIndex = 0;

    while (postAddress != NULL && currIndex < idx)
    {
        prev = postAddress;
        postAddress = NEXT(postAddress);
        currIndex++;
    }

    if (postAddress != NULL && INFO(postAddress).data_type == ENUM_TYPE_POST)
    {
        if (commentTreeList != NULL)
        {
            deleteCommentsByPostId(postId, commentTreeList);
        }

        freePost(INFO(postAddress).Element.post);

        if (prev == NULL)
        {
            FIRST(pl->postList) = NEXT(postAddress);
        }
        else
        {
            NEXT(prev) = NEXT(postAddress);
        }

        free(postAddress);

        printf("Post " BOLD CYAN "[%s]" RESET " dan seluruh komentar terkait berhasil dihapus.\n", postId);
    }
    else
    {
        printf("Error: Tidak dapat menghapus post.\n");
    }
}

// ======== Handler Functions ========

void handleCreatePost()
{
    if (!DB_SESSION.isLoggedIn)
    {
        printf("Maaf, anda belum login ke dalam sistem!\n");
        printf("Silahkan login terlebih dahulu dengan perintah LOGIN.\n");
        return;
    }

    SubgrodditList sl = {DB_SUBGRODDIT.subgrodditList};
    PostList pl = {DB_POSTS.postList};
    createPost(&sl, &pl);
}

void handleDeletePost()
{
    if (!DB_SESSION.isLoggedIn)
    {
        printf("Maaf, anda belum login ke dalam sistem!\n");
        printf("Silahkan login terlebih dahulu dengan perintah LOGIN.\n");
        return;
    }

    STARTWORD(USER_INPUT, NULL, NULL);
    if (EndWord)
    {
        printf("Missing arguments. Usage: DELETE_POST <POST_ID>\n");
        return;
    }

    char postId[256];
    int i;
    for (i = 0; i < currentWord.Length && i < 255; i++)
    {
        postId[i] = currentWord.TabWord[i];
    }
    postId[i] = '\0';

    PostList pl = {DB_POSTS.postList};
    deletePostById(&pl, postId, DB_SESSION.LoggedUser.userId, &DB_COMMENTS.commentTreeList, false);
    DB_POSTS.postList = pl.postList;
}

void handleViewPosts()
{
    if (!DB_SESSION.isLoggedIn)
    {
        printf("Maaf, anda belum login ke dalam sistem!\n");
        printf("Silahkan login terlebih dahulu dengan perintah LOGIN.\n");
        return;
    }

    STARTWORD(USER_INPUT, NULL, NULL);
    if (EndWord)
    {
        printf("Missing arguments. Usage: VIEW_POSTS <POST_ID>\n");
        return;
    }

    char postId[256];
    int i;
    for (i = 0; i < currentWord.Length && i < 255; i++)
    {
        postId[i] = currentWord.TabWord[i];
    }
    postId[i] = '\0';

    SubgrodditList sl = {DB_SUBGRODDIT.subgrodditList};
    PostList pl = {DB_POSTS.postList};
    UserList ul = {DB_USERS.userList};
    viewPost(&sl, &pl, &ul, DB_COMMENTS.commentTreeList, postId);
}
