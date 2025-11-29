#include "utils/string/stringOperation.h"

int str_length(const char *s) {
    int len = 0;
    while (s[len] != '\0') len++;
    return len;
}

void str_copy(char *dest, const char *src) {
    int i = 0;
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}
