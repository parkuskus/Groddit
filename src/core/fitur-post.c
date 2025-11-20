#include "../../header/core/fitur-post.h"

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
char* stringInput;
FILE* fileInput;

// ==================== Fungsi Sementara untuk Input

int scanConsole(char* content, int maxLength, int* out){
    int x = 0;
    STARTWORD(0, NULL, NULL);
    do{
        wordToString(&currentWord, content, currentWord.Length);
        concatString(content, " ");
        ADVWORD();
        out++;
        x++;
    }while (currentChar!= MARK);
    if (maxLength <= x) {
        printf("Telah mencapai maksimum kata. Silakan masukan dibawah %d kata.\n", maxLength);
        return 0;
    }
    return 1;
}

int scanConsoleLower(char* content, int maxLength, int* out){
    int x = 0;
    STARTWORD(0, NULL, NULL);
    do{
        wordToString(&currentWord, content, currentWord.Length);
        toLowerStr(&currentWord);
        concatString(content, " ");
        ADVWORD();
        out++;
        x++;
    }while (currentChar!= MARK);
    if (maxLength <= x) {
        printf("Telah mencapai maksimum kata. Silakan masukan dibawah %d kata.\n", maxLength);
        return 0;
    }
    return 1;
}

// Search
int findPostById(PostList *s, char *id)
{
    if (isEmpty(s->postList))
    {
        return 0;
    }
    
    Address p = FIRST(s->postList);
    int idx = 0;
    
    while (p != NULL)
    {
        if (INFO(p).data_type == ENUM_TYPE_POST)
        {
            Post s = INFO(p).Element.post;
            if (strcasecmp(s.postId, id) == 0)
            {
                return idx;
            }
        }
        p = NEXT(p);
        idx++;
    }
    
    return 0;
}

int findPostBySubgrodditId(PostList *s, char *subgrodditId)
{
    if (isEmpty(s->postList))
    {
        return 0;
    }
    
    Address p = FIRST(s->postList);
    int idx = 0;
    
    while (p != NULL)
    {
        if (INFO(p).data_type == ENUM_TYPE_POST)
        {
            Post s = INFO(p).Element.post;
            if (strcasecmp(s.subgrodditId, subgrodditId) == 0)
            {
                return idx;
            }
        }
        p = NEXT(p);
        idx++;
    }
    
    return 0;
}

Post* getPostAt(List l, int idx)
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

void createPost(SubgrodditList *s, PostList *pl){
    char subgrodditName[MAX_LENGTH_SUBGRODDIT];
    char content[MAX_LENGTH_CONTENT];
    char title[MAX_LENGTH_TITLE];
    printf("Masukkan nama Subgroddit:\n");
    printf(">> ");
    int out = 0;
    int a = scanConsoleLower(subgrodditName, MAX_LENGTH_SUBGRODDIT, &out);
    if (a){
        printf("Silakan coba lagi.\n");
        return;
    }
    if (out > 1){
        printf("Terdapat lebih dari satu kata, silakan coba lagi.");
    }
    
    if (!findSubgrodditByName(s->subgrodditList, content)){
        printf("Subgroddit r/random belum ditemukan!\n");
        printf("Gunakan perintah CREATE_SUBGRODDIT terlebih dahulu untuk membuatnya.\n");
        return;
    }

    printf("Masukkan judul post:\n");
    printf(">> ");
    out = 0;
    int a = scanConsole(title, MAX_LENGTH_TITLE, &out);

    printf("Masukkan konten post:\n");
    printf(">> ");
    out = 0;
    int a = scanConsole(content, MAX_LENGTH_CONTENT, &out);
    
    char id[20];
    sprintf(id, "P%03d", length(pl->postList) + 1);

    int idx = findSubgrodditByName(s,subgrodditName);
    Subgroddit * sgi = getSubgrodditAt(s->subgrodditList,idx);
    
    // Implementasi makePost dan insertLast, jangan lupa ganti kalau sudah ada User
    Post newPost = makePost(id,sgi->subgrodditId,NULL,title,content,getTimeNow(),0,0);
    ElType el;
    el.data_type = ENUM_TYPE_POST;
    el.Element.post = newPost;
    insertLast(&(pl->postList), el);
    printf("Post berhasil dibuat dengan ID: %s di Subgroddit %s!\n", id, sgi->name);
}

// View

void printSeparator() {
    printf("========================================\n");
}

void viewPost(SubgrodditList *sl, PostList *pl) {
    char id[50];
    int out = 0;

    printf("Masukkan ID Post:\n>> ");
    scanConsole(id, 3, &out);

    int idx = findPostById(pl, id);
    if (idx == 0) {
        printf("Post dengan ID %s tidak ditemukan\n", id);
        return;
    }

    Post *p = getPostAt(pl->postList, idx);
    if (p == NULL) {
        printf("Post dengan ID %s tidak ditemukan\n", id);
        return;
    }

    int sgIdx = findSubgrodditById(&(sl->subgrodditList), p->subgrodditId);
    Subgroddit *sg = getSubgrodditAt(sl->subgrodditList, sgIdx);
    
    // Print User Author, gatau
    printSeparator();
    printf("[%s] %s\n", sg->name, p->title);
    printf("oleh: ()\n");
    printSeparator();

    printf("%s\n\n", p->content);

    printf("↑ %d   ↓ %d\n\n", p->upvotes, p->downvotes);
    
    // Komentar nanti

    printSeparator();
}


// Delete

void deletePost(){
    // Nunggu komentar dkk :D
}