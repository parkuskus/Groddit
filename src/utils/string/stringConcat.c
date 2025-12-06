#include "utils/string/stringConcat.h"


void strConcat(char *str1, char *str2, char *dest){
    str_copy(dest, str1);
    str_copy(dest + str_length(str1), str2);
}