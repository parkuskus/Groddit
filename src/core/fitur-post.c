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

void scanConsole(){
    STARTWORD(1, NULL, NULL);
    do{
        for(int i= 0; i < currentWord.Length; i++){
            printf("%c", currentWord.TabWord[currentWord.Length-1-i]);
        }
        printf("\n");
        ADVWORD();
    }while (currentChar!= MARK);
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

void createPost(List *l){
    printf("Masukkan nama Subgroddit:\n");
    printf(">> ");
    scanConsole();
    
    if (!findSubgrodditByName(subgrodditList, currentWord.TabWord)){
        printf("Subgroddit r/random belum ditemukan!\n");
        printf("Gunakan perintah CREATE_SUBGRODDIT terlebih dahulu untuk membuatnya.\n");
        return;
    }

    printf("Masukkan judul post:\n");
    printf(">> ");
    scanConsole();
    

    printf("Masukkan konten post:\n");
    printf(">> ");
    scanConsole();

}

// View

void viewPost(){

}

// Delete

void deletePost(){

}