#include <stdio.h>
#include <stdlib.h>
// #include <unistd.h>

#include "core/ascii.h"
#include "utils/mesin/mesinkata.h"
#include "adt/adt-sederhana/user.h"
#include "adt/adt-list-linier/list-linier.h"
#include "adt/adt-sederhana/datetime.h"

#include "core/pengguna.h"
#include "core/database.h"
#include "utils/wordutils.h"
#include "utils/stringutils.h"
#include "core/profil.h"

boolean userIdExists(char *id)
{
    Address p = DB_USERS.userList;

    while (p != NULL)
    {
        if (myStrCmp(INFO(p).Element.user.userId, id) == 0)
        {
            return true;
        }
        p = NEXT(p);
    }

    return false;
}

static void genNextUserId(char *outId, int outSize)
{
    (void)outSize;
    char tmp[16];
    int n;

    while (true)
    {
        n = GLOBAL_USER_ID_COUNTER++;

        int d1 = (n / 100) % 10;
        int d2 = (n / 10) % 10;
        int d3 = n % 10;

        tmp[0] = 'U';
        tmp[1] = 'S';
        tmp[2] = 'E';
        tmp[3] = 'R';
        tmp[4] = '0' + d1;
        tmp[5] = '0' + d2;
        tmp[6] = '0' + d3;
        tmp[7] = '\0';

        if (!userIdExists(tmp))
        {
            break;
        }
    }

    myStrCpy(outId, tmp);
}

static int usernameValid(const char *username)
{
    if (username == NULL)
        return 0;
    int len = myStrLen(username);
    if (len == 0 || len > 255)
        return 0;

    for (int i = 0; i < len; i++)
    {
        if (!((username[i] >= 'A' && username[i] <= 'Z') || (username[i] >= 'a' && username[i] <= 'z') || (username[i] >= '0' && username[i] <= '9') || username[i] == '_'))
        {
            return 0;
        }
    }
    return 1;
}

static int passwordValid(const char *password)
{
    int len = myStrLen(password);
    return (len >= 8 && len <= 20);
}

void handleRegister()
{
    printf("Masukkan username:\n");
    STARTWORD(USER_INPUT, NULL, NULL);

    char uname[256];
    wordToString(&currentWord, uname, sizeof(uname));

    if (!usernameValid(uname))
    {
        printf("Input username tidak valid!\n");
        return;
    }
    if (isUserExistInList(DB_USERS, uname))
    {
        printf("Maaf, username %s sudah terdaftar :(. Harap pilih username yang lain.\n", uname);
        return;
    }

    printf("Masukkan kata sandi:\n");
    STARTWORD(USER_INPUT, NULL, NULL);

    char pwd[64];
    wordToString(&currentWord, pwd, sizeof(pwd));

    if (!passwordValid(pwd))
    {
        printf("Panjang kata sandi harus antara 8 sampai 20 karakter!\n");
        return;
    }

    char newId[16];
    genNextUserId(newId, sizeof(newId));
    DateTime createdAt = getTimeNow();

    User newUser = makeuser(newId, uname, pwd, 0, createdAt);

    ElType e;
    e.data_type = ENUM_TYPE_USER;
    e.Element.user = newUser;
    // determine next mapping char for social graph (same scheme as loadUsers)
    int existingCount = 0;
    List tmpIt = DB_USERS.userList;
    while (tmpIt != NULL)
    {
        existingCount++;
        tmpIt = NEXT(tmpIt);
    }

    insertLast(&DB_USERS.userList, e);

    // add a new vertex to the social graph so this user can be followed
    // mapping char: '0' + existingCount
    char newVertexChar = (char)('0' + existingCount);
    DB_SOCIAL.socialGraph = addVertex(DB_SOCIAL.socialGraph, newVertexChar);

    printf("Akun dengan username" GREEN "%s" RESET" berhasil didaftarkan! Silahkan gunakan perintah LOGIN untuk mengakses fitur-fitur Groddit\n", uname);
}

void handleLogin()
{
    if (DB_SESSION.isLoggedIn)
    {
        printf("Anda sudah login sebagai %s\n", DB_SESSION.LoggedUser.username);
        return;
    }

    printf("Masukkan username:\n");
    STARTWORD(USER_INPUT, NULL, NULL);

    char uname[256];
    wordToString(&currentWord, uname, sizeof(uname));

    printf("Masukkan kata sandi:\n");
    STARTWORD(USER_INPUT, NULL, NULL);

    char pwd[64];
    wordToString(&currentWord, pwd, sizeof(pwd));

    if (!isUserExistInList(DB_USERS, uname))
    {
        printf("Username atau password salah!\n");
        return;
    }

    User temp;
    copyProfil(DB_USERS, uname, &temp);

    if (myStrCmp(temp.password, pwd) != 0)
    {
        printf("Username atau password salah!\n");
        return;
    }

    DB_SESSION.isLoggedIn = 1;
    DB_SESSION.LoggedUser = makeuser(
        temp.userId,
        temp.username,
        temp.password,
        temp.karma,
        temp.createdAt);

    printf(PORANGE"Login berhasil, selamat datang di Groddit!\n"RESET);
}

void handleLogout()
{
    if (!DB_SESSION.isLoggedIn)
    {
        printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
        return;
    }

    freeUser(DB_SESSION.LoggedUser);
    DB_SESSION.isLoggedIn = 0;

    printf(PORANGE "Anda berhasil logout.\n" RESET);
    for (int i = 3; i > 0; i--) {
        #ifdef _WIN32
            Sleep(1000);
        #else
            sleep(1);
        #endif
    }
    systemClear();
    title();
}

void handleQuit()
{
    if (DB_SESSION.isLoggedIn)
    {
        freeUser(DB_SESSION.LoggedUser);
        DB_SESSION.isLoggedIn = 0;
    }

    printf("Anda telah memilih opsi untuk keluar dari program Groddit!\n" GREEN "Terima kasih telah menggunakan Groddit...\n\n" RESET);
    for (int i = 3; i > 0; i--) {
        printf(PORANGE "Sistem akan keluar dalam\n" RESET);
        printf(PORANGE "%d\n" RESET, i);
        #ifdef _WIN32
            Sleep(1000);
        #else
            sleep(1);
        #endif
    }
    systemClear();
    exit(0);
}

void handleMenu()
{
    printf("\n");
    printf(BOLD PORANGE "╔════════════════════════════════════════════════════════════╗\n" RESET);
    printf(BOLD PORANGE "║" RESET BOLD WHITE "                        MENU GRODDIT                        " RESET BOLD YELLOW "║\n" RESET);
    printf(BOLD YELLOW "╚════════════════════════════════════════════════════════════╝\n" RESET);
    printf("\n");

    if (!DB_SESSION.isLoggedIn)
    {
        printf(DIM "  Anda belum login. Perintah yang tersedia:\n\n" RESET);
        
        printf(BOLD YELLOW "  ┌─ PENGGUNA ─────────────────────────────────────────────┐\n" RESET);
        printf(YELLOW "  │" RESET "  " BOLD GREEN "REGISTER" RESET "          " DIM "- Daftar akun baru" RESET "                  " YELLOW "│\n" RESET);
        printf(YELLOW "  │" RESET "  " BOLD GREEN "LOGIN" RESET "             " DIM "- Masuk ke akun" RESET "                     " YELLOW "│\n" RESET);
        printf(YELLOW "  │" RESET "  " BOLD RED "QUIT" RESET "              " DIM "- Keluar dari program" RESET "               " YELLOW "│\n" RESET);
        printf(BOLD YELLOW "  └────────────────────────────────────────────────────────┘\n\n" RESET);
        
        printf(BOLD BLUE "  ┌─ SAVE & LOAD ───────────────────────────────────────────┐\n" RESET);
        printf(BLUE "  │" RESET "  " BOLD CYAN "LOAD" RESET "              " DIM "- Muat data dari file" RESET "                " BLUE "│\n" RESET);
        printf(BOLD BLUE "  └─────────────────────────────────────────────────────────┘\n\n" RESET);
    }
    else
    {
        printf(BOLD GREEN "  Selamat datang, " BOLD WHITE "%s" RESET BOLD GREEN "!\n" RESET, DB_SESSION.LoggedUser.username);
        printf(DIM "  Perintah yang tersedia:\n\n" RESET);
        
        printf(BOLD YELLOW "  ┌─ PENGGUNA ─────────────────────────────────────────────┐\n" RESET);
        printf(YELLOW "  │" RESET "  " BOLD GREEN "LOGOUT" RESET "            " DIM "- Keluar dari akun" RESET "                  " YELLOW "│\n" RESET);
        printf(YELLOW "  │" RESET "  " BOLD RED "QUIT" RESET "              " DIM "- Keluar dari program" RESET "               " YELLOW "│\n" RESET);
        printf(BOLD YELLOW "  └────────────────────────────────────────────────────────┘\n\n" RESET);
        
        printf(BOLD MAGENTA "  ┌─ PROFIL ───────────────────────────────────────────────┐\n" RESET);
        printf(MAGENTA "  │" RESET "  " BOLD CYAN "PROFILE" RESET "           " DIM "- Lihat profil pengguna" RESET "             " MAGENTA "│\n" RESET);
        printf(BOLD MAGENTA "  └────────────────────────────────────────────────────────┘\n\n" RESET);
        
        printf(BOLD GREEN "  ┌─ SUBGRODDIT ───────────────────────────────────────────┐\n" RESET);
        printf(GREEN "  │" RESET "  " BOLD CYAN "CREATE_SUBGRODDIT" RESET " " DIM "- Buat subgroddit baru" RESET "              " GREEN "│\n" RESET);
        printf(GREEN "  │" RESET "  " BOLD CYAN "VIEW_SUBGRODDIT" RESET "   " DIM "- Lihat daftar subgroddit" RESET "           " GREEN "│\n" RESET);
        printf(BOLD GREEN "  └────────────────────────────────────────────────────────┘\n\n" RESET);
        
        printf(BOLD BLUE "  ┌─ POST ─────────────────────────────────────────────────┐\n" RESET);
        printf(BLUE "  │" RESET "  " BOLD CYAN "POST" RESET "              " DIM "- Buat post baru" RESET "                    " BLUE "│\n" RESET);
        printf(BLUE "  │" RESET "  " BOLD CYAN "DELETE_POST" RESET "       " DIM "- Hapus post" RESET "                        " BLUE "│\n" RESET);
        printf(BLUE "  │" RESET "  " BOLD CYAN "VIEW_POST" RESET "         " DIM "- Lihat daftar post" RESET "                 " BLUE "│\n" RESET);
        printf(BOLD BLUE "  └────────────────────────────────────────────────────────┘\n\n" RESET);
        
        printf(BOLD PORANGE"  ┌─ COMMENT & REPLY ──────────────────────────────────────┐\n" RESET);
        printf(PORANGE "  │" RESET "  " BOLD CYAN "COMMENT" RESET "           " DIM "- Buat komentar/balasan" RESET "             " PORANGE "│\n" RESET);
        printf(PORANGE "  │" RESET "  " BOLD CYAN "DELETE_COMMENT" RESET "    " DIM "- Hapus komentar" RESET "                    " PORANGE "│\n" RESET);
        printf(BOLD PORANGE"  └────────────────────────────────────────────────────────┘\n\n" RESET);
        
        printf(BOLD YELLOW "  ┌─ VOTING ───────────────────────────────────────────────┐\n" RESET);
        printf(YELLOW "  │" RESET "  " BOLD GREEN "UPVOTE_POST" RESET "       " DIM "- Upvote post" RESET "                       " YELLOW "│\n" RESET);
        printf(YELLOW "  │" RESET "  " BOLD RED "DOWNVOTE_POST" RESET "     " DIM "- Downvote post" RESET "                     " YELLOW "│\n" RESET);
        printf(YELLOW "  │" RESET "  " BOLD WHITE "UNDO_VOTE_POST" RESET "    " DIM "- Batalkan vote post" RESET "                " YELLOW "│\n" RESET);
        printf(YELLOW "  │" RESET "  " BOLD GREEN "UPVOTE_COMMENT" RESET "    " DIM "- Upvote komentar" RESET "                   " YELLOW "│\n" RESET);
        printf(YELLOW "  │" RESET "  " BOLD RED "DOWNVOTE_COMMENT" RESET "  " DIM "- Downvote komentar" RESET "                 " YELLOW "│\n" RESET);
        printf(YELLOW "  │" RESET "  " BOLD WHITE "UNDO_VOTE_COMMENT" RESET " " DIM "- Batalkan vote komentar" RESET "            " YELLOW "│\n" RESET);
        printf(BOLD YELLOW "  └────────────────────────────────────────────────────────┘\n\n" RESET);
        
        printf(BOLD MAGENTA "  ┌─ SOCIAL ───────────────────────────────────────────────┐\n" RESET);
        printf(MAGENTA "  │" RESET "  " BOLD CYAN "FOLLOW" RESET "            " DIM "- Ikuti pengguna" RESET "                    " MAGENTA "│\n" RESET);
        printf(MAGENTA "  │" RESET "  " BOLD CYAN "UNFOLLOW" RESET "          " DIM "- Berhenti mengikuti" RESET "                " MAGENTA "│\n" RESET);
        printf(MAGENTA "  │" RESET "  " BOLD CYAN "FOLLOWERS" RESET "         " DIM "- Lihat pengikut" RESET "                    " MAGENTA "│\n" RESET);
        printf(MAGENTA "  │" RESET "  " BOLD CYAN "FOLLOWING" RESET "         " DIM "- Lihat yang diikuti" RESET "                " MAGENTA "│\n" RESET);
        printf(BOLD MAGENTA "  └────────────────────────────────────────────────────────┘\n\n" RESET);
        
        printf(BOLD BLUE "  ┌─ SAVE & LOAD ─────────────────────────────────────────┐\n" RESET);
        printf(BLUE "  │" RESET "  " BOLD CYAN "SAVE" RESET "              " DIM "- Simpan data ke file" RESET "              " BLUE "│\n" RESET);
        printf(BLUE "  │" RESET "  " BOLD CYAN "LOAD" RESET "              " DIM "- Muat data dari file" RESET "              " BLUE "│\n" RESET);
        printf(BOLD BLUE "  └───────────────────────────────────────────────────────┘\n\n" RESET);
    }
    
    printf(DIM "  Ketik " RESET BOLD CYAN "\"MENU;\"" RESET DIM " untuk melihat daftar perintah ini lagi.\n" RESET);
    printf("\n");
}
