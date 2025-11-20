#ifndef FITURPOST_H
#define FITURPOST_H

#include "../adt/adt-list-linier/list-linier.h"
#include "../core/fitur-subgroddit.h"
#include "../utils/mesin/mesinkata.h"
#include "../utils/stringutils.c"
#include "../utils/wordutils.c"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH_CONTENT 500
#define MAX_LENGTH_TITLE 255

extern char* stringInput;
extern FILE* fileInput;
extern SubgrodditList subgrodditList;

#endif