#include "header/utils/stringutils.h"
#include "header/utils/string/stringOperation.h" 
#include <stdio.h>

int myStrLen(const char *s) {
    if (s == NULL){
        return 0;
    }
    return str_length(s);
}

void myStrCpy(char *dest, const char *src) {
    if (dest == NULL){
        return;
    }
    if (src == NULL){
        { dest[0] = '\0'; return; }
    }
    str_copy(dest, src);
}

int myStrCmp(const char *a, const char *b) {
    if (a == NULL && b == NULL){
        return 0;
    }
    if (a == NULL){
        return -1;
    }
    if (b == NULL){
        return 1;
    }
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        unsigned char ca = (unsigned char)a[i];
        unsigned char cb = (unsigned char)b[i];
        if (ca != cb){
            return ca - cb;
        }
        i++;
    }
    return (unsigned char)a[i] - (unsigned char)b[i];
}

void toUpperStr(char *s) {
    if (!s){
        return;
    }
    int i = 0;
    while (s[i] != '\0') {
        if (s[i] >= 'a' && s[i] <= 'z') s[i] = s[i] - 'a' + 'A';
        i++;
    }
}
