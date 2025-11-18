#include <stdio.h>
#include <stdlib.h>
#include "adt/adt-sederhana/user.h"

void profil(User u1, boolean login)
{
    // Kasus pengguna tidak login
    if (!login)
    {
        printf("Maaf, anda belum login ke dalam sistem!\n");
        printf("Silahkan login terlebih dahulu dengan akun anda\n");
    }
    // Kasus pengguna login
    else
    {
    }
}