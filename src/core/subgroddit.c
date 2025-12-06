#include "core/subgroddit.h"
#include "core/profil.h"
#include "core/database.h"
#include "core/ascii.h"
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
        printf(BOLD RED "Nama Subgroddit tidak valid!" RESET "\n");
        printf(DIM "Nama harus diawali dengan \"r/\" dan hanya mengandung alfanumerik dan underscore." RESET "\n");
        return;
    }
    
    if (findSubgrodditByName(s, name) != -1)
    {
        printf(BOLD YELLOW "Subgroddit " MAGENTA "%s" YELLOW " sudah ada!" RESET "\n", name);
        printf(DIM "Gunakan nama lain untuk Subgroddit baru." RESET "\n");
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
    
    printf(BOLD GREEN "Subgroddit " MAGENTA "%s" GREEN " berhasil dibuat!" RESET "\n", name);
    printf(DIM "Kamu dapat mulai membuat post di dalamnya dengan perintah " RESET BOLD CYAN "POST" RESET DIM "." RESET "\n");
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
        printf(BOLD RED "Subgroddit " MAGENTA "%s" RED " belum ditemukan!" RESET "\n", name);
        printf(DIM "Gunakan perintah " RESET BOLD CYAN "CREATE_SUBGRODDIT" RESET DIM " untuk membuatnya terlebih dahulu." RESET "\n");
        return;
    }
    
    if (myStrCmp(mode, "HOT") != 0 && myStrCmp(mode, "NEW") != 0)
    {
        printf(BOLD RED "Mode " YELLOW "%s" RED " tidak dikenali!" RESET "\n", mode);
        printf(DIM "Gunakan " RESET BOLD "HOT" RESET DIM " atau " RESET BOLD "NEW" RESET DIM " sebagai mode yang valid." RESET "\n");
        return;
    }
    
    if (myStrCmp(order, "INCR") != 0 && myStrCmp(order, "DECR") != 0)
    {
        printf(BOLD RED "Order " YELLOW "%s" RED " tidak dikenali!" RESET "\n", order);
        printf(DIM "Gunakan " RESET BOLD "INCR" RESET DIM " atau " RESET BOLD "DECR" RESET DIM " sebagai order yang valid." RESET "\n");
        return;
    }
    
    Subgroddit *sub = getSubgrodditAt(s->subgrodditList, idx);
    
    if (sub == NULL)
    {
        printf(BOLD RED "Segmentation Fault" RESET "\n");
        printf(DIM "Tidak dapat mengakses subgroddit!" RESET "\n");
        return;
    }
    
    printf("=========================================\n");
    if (myStrCmp(mode, "HOT") == 0)
    {
        if (myStrCmp(order, "DECR") == 0) {
            printf(BOLD "Subgroddit: " MAGENTA "%s" RESET " " DIM "(sorted by " RESET BOLD PORANGE "HOT" RESET " " BOLD RED "↓" RESET DIM ")" RESET "\n", name);
        } else {
            printf(BOLD "Subgroddit: " MAGENTA "%s" RESET " " DIM "(sorted by " RESET BOLD PORANGE "HOT" RESET " " BOLD GREEN "↑" RESET DIM ")" RESET "\n", name);
        }
    }
    else
    {
        if (myStrCmp(order, "DECR") == 0) {
            printf(BOLD "Subgroddit: " MAGENTA "%s" RESET " " DIM "(sorted by " RESET BOLD CYAN "NEW" RESET " " BOLD RED "↓" RESET DIM ")" RESET "\n", name);
        } else {
            printf(BOLD "Subgroddit: " MAGENTA "%s" RESET " " DIM "(sorted by " RESET BOLD CYAN "NEW" RESET " " BOLD GREEN "↑" RESET DIM ")" RESET "\n", name);
        }
    }
    printf("=========================================\n\n");
    
    if (isEmpty(l->postList))
    {
        printf(DIM "Belum ada post di subgroddit ini." RESET "\n\n");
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
            printf(DIM "Belum ada post di subgroddit ini." RESET "\n");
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
                printf(BOLD YELLOW "%d." RESET " " DIM "[" RESET BOLD CYAN "%s" RESET DIM "]" RESET " %s (" BOLD GREEN "%d↑" RESET " / " BOLD RED "%d↓" RESET ") - " DIM "oleh" RESET " " BOLD "%s" RESET "\n", 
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
    printf(DIM "Gunakan " RESET BOLD CYAN "VIEW_POST <ID>" RESET DIM " untuk melihat detail postingan." RESET "\n");}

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