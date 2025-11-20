#include <stdio.h>

#include "header/utils/mesin/mesinkata.h"
#include "header/utils/stringutils.h"
#include "header/utils/wordutils.h"

#include "header/core/database.h"
#include "header/core/perintah.h"   
#include "header/core/pengguna.h"   

int main() {
    printf("DRIVER PERINTAH\n");
    printf("Fitur:\n");
    printf("- Command parser (REGISTER, LOGIN, LOGOUT, QUIT)\n");
    printf("- Integrasi dengan pengguna.c\n");
    printf("\n\n");

    main_loop();   

    return 0;
}
