#include <stdio.h>
#include "utils/mesin/mesinkata.h"
#include "utils/mesin/mesinkarakter.h"

void printWord(Word w) {
    for (int i = 0; i < w.Length; i++) {
        putchar(w.TabWord[i]);
    }
}
/**
 * @brief cara menggunakan driver untuk mesin kata-karakter.
 * gcc -o a ./src/driver/utils/mesin/driver-mesin-kata-karakter.c ./src/utils/mesin/mesinkarakter.c ./src/utils/mesin/mesinkata.c -I src/header
 * @param namafile nama file yang digunakan harus merupakan alamat absolut dari pemilik laptop
 * namafile dapat diganti pada line 36, fopen("namafile", "r")
 */


int main() {
    //=== INPUT MODE 3 (STRING_INPUT) === 
    printf("=== TEST STRING INPUT ===\n");
    char testString[] = "Halo ini adalah test mesin kata;";
    STARTWORD(STRING_INPUT, testString, NULL);

    while (!EndWord) {
        printf("Word: '");
        printWord(currentWord);
        printf("'\n");
        ADVWORD();
    }
    printf("=== END STRING INPUT ===\n\n");


    //=== INPUT MODE 2 (FILE_INPUT) ===
    printf("=== TEST FILE INPUT ===\n");

    FILE *f = fopen("/home/celtors/Programming/C Project/if2110-tubes-2025-k02-k-1/src/driver/utils/mesin/driver-test.txt", "r");
    if (f == NULL) {
        printf("Cannot open driver-test.txt. Please create file.\n");
    } else {
        STARTWORD(FILE_INPUT, NULL, f);

        while (!EndWord) {
            printf("Word: '");
            printWord(currentWord);
            printf("'\n");
            ADVWORD();
        }
    }
    printf("=== END FILE INPUT ===\n\n");


    //=== INPUT MODE 0 (USER_INPUT) ===
    printf("=== TEST USER INPUT ===\n");
    printf("Type some text (end with ';'):\n> ");

    STARTWORD(USER_INPUT, NULL, NULL);

    while (!EndWord) {
        printf("Word: '");
        printWord(currentWord);
        printf("'\n");
        ADVWORD();
    }

    printf("=== END USER INPUT ===\n");

    return 0;
}
