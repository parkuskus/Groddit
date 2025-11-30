#include "utils/string/stringConcat.h"
#include "utils/string/stringOperation.h"

char *strConcat(char *str1, char *str2){
    int newStrLen, traverse;

    newStrLen = str_length(str1) + str_length(str2) - 1;
    char str3[newStrLen];
    traverse = 0;

    while (traverse < str_length(str1) - 1){
        str3[traverse] = str1[traverse];
    }
    traverse = 0;

    while (traverse < str_length(str2) - 1){
        str3[traverse] = str2[traverse];
    }
    str3[newStrLen-1] = '\0';

    return str3;
}