#include "core/subgroddit.h"
#include "core/profil.h"
#include "core/database.h"
#include "utils/mesin/mesinkata.h"
#include "utils/wordutils.h"

// Anggapan: Case Insensitive

// Fungsi/Prosedur yang harus diimplementasi:
// 1. Fungsi Create SUBGRODDIT baru
// 2. Fungsi View Post dari suatu Kategori SUBGRODDIT

int findSubgrodditByName(SubgrodditList *s, char *name)
{
    if (isEmpty(s->subgrodditList))
    {
        return -1;
    }
    
    Address p = FIRST(s->subgrodditList);
    int idx = 0;
    
    while (p != NULL)
    {
        if (INFO(p).data_type == ENUM_TYPE_SUBGRODDIT)
        {
            Subgroddit s = INFO(p).Element.subgroddit;
            if (myStrCaseCmp(s.name, name) == 0)
            {
                return idx;
            }
        }
        p = NEXT(p);
        idx++;
    }
    
    return -1;
}

int findSubgrodditById(SubgrodditList *s, char *id) {
    if (isEmpty(s->subgrodditList)) {
        return -1;
    }

    Address p = FIRST(s->subgrodditList);
    int idx = 0;

    while (p != NULL) {
        if (INFO(p).data_type == ENUM_TYPE_SUBGRODDIT) {
            Subgroddit sg = INFO(p).Element.subgroddit;

            if (myStrCaseCmp(sg.subgrodditId, id) == 0) {
                return idx;
            }
        }
        p = NEXT(p);
        idx++;
    }

    return -1; 
}


void createSubgroddit(SubgrodditList *s, char *name)
{
    if (!isValidSubgrodditName(name))
    {
        printf("Nama Subgroddit tidak valid!\n");
        printf("Nama harus diawali dengan \"r/\" dan hanya mengandung alfanumerik dan underscore.\n");
        return;
    }
    
    if (findSubgrodditByName(s, name) != -1)
    {
        printf("Subgroddit %s sudah ada!\n", name);
        printf("Gunakan nama lain untuk Subgroddit baru.\n");
        return;
    }
    
    // Apakah mungkin subgroddit dihapus? Kalau iya, tidak boleh pakai length huhu
    char id[20];
    sprintf(id, "S%03d", length(s->subgrodditList) + 1);
    
    Subgroddit new_sub = makeSubgroddit(id, name);
    
    ElType el;
    el.data_type = ENUM_TYPE_SUBGRODDIT;
    el.Element.subgroddit = new_sub;
    
    insertLast(&(s->subgrodditList), el);
    
    printf("Subgroddit %s berhasil dibuat!\n", name);
    printf("Kamu dapat mulai membuat post di dalamnya dengan perintah POST.\n");
    // Implementasi nanti, sekalian implementasi buat graf
}

Subgroddit* getSubgrodditAt(List l, int idx)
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
    
    if (p != NULL && INFO(p).data_type == ENUM_TYPE_SUBGRODDIT)
    {
        return &(INFO(p).Element.subgroddit); // Something might be wrong here
    }
    
    return NULL;
}

void viewSubgroddit(SubgrodditList *s, PostList *l, UserList *ul, char *name, char *mode, char *order)
{
    int idx = findSubgrodditByName(s, name);
    
    if (idx == -1)
    {
        printf("Subgroddit %s belum ditemukan!\n", name);
        printf("Gunakan perintah CREATE_SUBGRODDIT untuk membuatnya terlebih dahulu.\n");
        return;
    }
    
    if (myStrCmp(mode, "HOT") != 0 && myStrCmp(mode, "NEW") != 0)
    {
        printf("Mode %s tidak dikenali!\n", mode);
        printf("Gunakan HOT atau NEW sebagai mode yang valid.\n");
        return;
    }
    
    if (myStrCmp(order, "INCR") != 0 && myStrCmp(order, "DECR") != 0)
    {
        printf("Order %s tidak dikenali!\n", order);
        printf("Gunakan INCR atau DECR sebagai order yang valid.\n");
        return;
    }
    
    Subgroddit *sub = getSubgrodditAt(s->subgrodditList, idx);
    
    if (sub == NULL)
    {
        printf("Error: Segmentation Fault\n");
        printf("Tidak dapat mengakses subgroddit!\n");
        return;
    }
    
    printf("=========================================\n");
    if (myStrCmp(mode, "HOT") == 0)
    {
        if (myStrCmp(order, "DECR") == 0) {
            printf("Subgroddit: %s (sorted by HOT ↓)\n", name);
        } else {
            printf("Subgroddit: %s (sorted by HOT ↑)\n", name);
        }
    }
    else
    {
        if (myStrCmp(order, "DECR") == 0) {
            printf("Subgroddit: %s (sorted by NEW ↓)\n", name);
        } else {
            printf("Subgroddit: %s (sorted by NEW ↑)\n", name);
        }
    }
    printf("=========================================\n\n");
    
    if (isEmpty(l->postList))
    {
        printf("Belum ada post di subgroddit ini.\n\n");
    }
    else
    {
        Address p = FIRST(l->postList);
        int count = 0;
        
        while (p != NULL)
        {
            if (INFO(p).data_type == ENUM_TYPE_POST)
            {
                Post post = INFO(p).Element.post;
                if (myStrCaseCmp(post.subgrodditId, sub->subgrodditId) == 0)
                {
                    count++;
                }
            }
            p = NEXT(p);
        }
        
        if (count == 0)
        {
            printf("Belum ada post di subgroddit ini.\n");
        }
        else
        {
            Post *posts = (Post *)malloc(count * sizeof(Post));
            int i = 0;
            
            p = FIRST(l->postList);
            while (p != NULL)
            {
                if (INFO(p).data_type == ENUM_TYPE_POST)
                {
                    Post post = INFO(p).Element.post;
                    if (myStrCaseCmp(post.subgrodditId, sub->subgrodditId) == 0)
                    {
                        posts[i++] = post;
                    }
                }
                p = NEXT(p);
            }
            
            for (i = 0; i < count - 1; i++)
            {
                for (int j = i + 1; j < count; j++)
                {
                    int shouldSwap = 0;
                    
                    if (myStrCmp(mode, "HOT") == 0)
                    {
                        int score_i = posts[i].upvotes - posts[i].downvotes;
                        int score_j = posts[j].upvotes - posts[j].downvotes;
                        
                        if (myStrCmp(order, "INCR") == 0)
                        {
                            shouldSwap = (score_i > score_j);
                        }
                        else 
                        {
                            shouldSwap = (score_i < score_j);
                        }
                    }
                    else 
                    {
                        time_t time_i = mktime(&posts[i].createdAt);
                        time_t time_j = mktime(&posts[j].createdAt);
                        
                        if (myStrCmp(order, "INCR") == 0)
                        {
                            shouldSwap = (time_i > time_j);
                        }
                        else // DECR
                        {
                            shouldSwap = (time_i < time_j);
                        }
                    }
                    
                    if (shouldSwap)
                    {
                        Post temp = posts[i];
                        posts[i] = posts[j];
                        posts[j] = temp;
                    }
                }
            }
             
            for (i = 0; i < count; i++)
            {
                printf("%d. [%s] %s (%d↑ / %d↓) - oleh %s\n", 
                       i + 1, 
                       posts[i].postId, 
                       posts[i].title,
                       posts[i].upvotes,
                       posts[i].downvotes,
                       getUsernameById(*ul, posts[i].authorId));
            }
            
            free(posts);
        }
    }

    printf("\n=========================================\n");
    printf("Gunakan VIEW_POST <ID> untuk melihat detail postingan.\n");
}

void freeSubgrodditList(SubgrodditList *s)
{
    Address p = FIRST(s->subgrodditList);
    Address temp;
    
    while (p != NULL)
    {
        if (INFO(p).data_type == ENUM_TYPE_SUBGRODDIT)
        {
            freeSubgroddit((INFO(p).Element.subgroddit));
        }
        temp = p;
        p = NEXT(p);
        free(temp);
    }
    
    FIRST(s->subgrodditList) = NULL;
}

void initSubgrodditList(SubgrodditList *s)
{
    CreateList(&(s->subgrodditList));
}

// ======== Handler Functions ========

void handleCreateSubgroddit()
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
        printf("Usage: CREATE_SUBGRODDIT <nama_subgroddit>\n");
        return;
    }

    char name[MAX_LENGTH_SUBGRODDIT];
    wordToString(&currentWord, name, sizeof(name));

    SubgrodditList sl = {DB_SUBGRODDIT.subgrodditList};
    createSubgroddit(&sl, name);
    DB_SUBGRODDIT.subgrodditList = sl.subgrodditList;
}

void handleViewSubgroddits()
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
        printf("Usage: VIEW_SUBGRODDITS <nama_subgroddit> <mode> <order>\n");
        printf("Mode: HOT atau NEW\n");
        printf("Order: INCR atau DECR\n");
        return;
    }

    char name[MAX_LENGTH_SUBGRODDIT];
    wordToString(&currentWord, name, sizeof(name));

    STARTWORD(USER_INPUT, NULL, NULL);
    if (EndWord)
    {
        printf("Usage: VIEW_SUBGRODDITS <nama_subgroddit> <mode> <order>\n");
        return;
    }

    char mode[10];
    wordToString(&currentWord, mode, sizeof(mode));

    STARTWORD(USER_INPUT, NULL, NULL);
    if (EndWord)
    {
        printf("Usage: VIEW_SUBGRODDITS <nama_subgroddit> <mode> <order>\n");
        return;
    }

    char order[10];
    wordToString(&currentWord, order, sizeof(order));

    SubgrodditList sl = {DB_SUBGRODDIT.subgrodditList};
    PostList pl = {DB_POSTS.postList};
    UserList ul = {DB_USERS.userList};
    viewSubgroddit(&sl, &pl, &ul, name, mode, order);
}