#ifndef FITURSUBGRODDIT_H
#define FITURSUBGRODDIT_H

#include "../adt/adt-list-linier/list-linier.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX_LENGTH_SUBGRODDIT 255

int findSubgrodditByName(SubgrodditList *s, char *name);

int findSubgrodditByName(SubgrodditList *s, char *name);

void createSubgroddit(SubgrodditList *s, char *name);

Subgroddit* getSubgrodditAt(List l, int idx);

void viewSubgroddit(SubgrodditList *s, PostList *l, char *name, char *mode, char *order);

void freeSubgrodditList(SubgrodditList *s);

void initSubgrodditList(SubgrodditList *s);

#endif
