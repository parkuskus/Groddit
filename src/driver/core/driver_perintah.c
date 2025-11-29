#include <stdio.h>

#include "utils/mesin/mesinkata.h"
#include "utils/stringutils.h"
#include "utils/wordutils.h"

#include "core/database.h"
#include "core/perintah.h"
#include "core/pengguna.h"

int main() {
    printf("DRIVER PERINTAH\n");
    printf("Fitur:\n");
    printf("- Command parser (REGISTER, LOGIN, LOGOUT, QUIT)\n");
    printf("- Integrasi dengan pengguna.c\n");
    printf("\n\n");

    main_loop();   

    return 0;
}
