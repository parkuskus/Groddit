#ifndef STRINGUTILS_H
#define STRINGUTILS_H

int myStrLen(const char *s);
void myStrCpy(char *dest, const char *src);
int myStrCmp(const char *a, const char *b); 
void toUpperStr(char *s); 
char toLowerChar(char c);
void toLowerStr(char* s);
int myStrNCmp(const char *s1, const char *s2, int n);
int myStrCaseCmp(const char *s1, const char *s2);
void concatString(char *dest, const char *src);

#endif
