#include "utils/stringutils.h"
#include "utils/string/stringOperation.h"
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

char toLowerChar(char c) {
    if (c >= 'A' && c <= 'Z') {
        return c + ('a' - 'A');
    }
    return c;
}

void toLowerStr(char* s){
    if (!s){
        return;
    }
    int i = 0;
    while (s[i] != '\0') {
        s[i] = toLowerChar(s[i]);
        i++;
    }
    return;
}

int myStrNCmp(const char *s1, const char *s2, int n){
    for (int i = 0; i < n; i++) {
        if (s1[i] != s2[i]) {
            return (unsigned char)s1[i] - (unsigned char)s2[i];
        }

        if (s1[i] == '\0' || s2[i] == '\0') {
            return 0;
        }
    }
    return 0;  
}

int myStrCaseCmp(const char *s1, const char *s2){
    int i = 0;

    while (s1[i] != '\0' && s2[i] != '\0') {
        char c1 = toLowerChar(s1[i]);
        char c2 = toLowerChar(s2[i]);

        if (c1 != c2) {
            return (unsigned char)c1 - (unsigned char)c2;
        }
        i++;
    }
    return toLowerChar(s1[i]) - toLowerChar(s2[i]);
}

// Recheck, possible segmentation fault
void concatString(char *dest, const char *src) {
    int i = 0;
    int j = 0;

    while (dest[i] != '\0') {
        i++;
    }

    while (src[j] != '\0') {
        dest[i++] = src[j++];
    }

    dest[i] = '\0'; 
}
