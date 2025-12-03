#ifndef FITURSUBGRODDIT_H
#define FITURSUBGRODDIT_H

#include "adt/adt-list-linier/list-linier.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LENGTH_SUBGRODDIT 255

int findSubgrodditByName(SubgrodditList *s, char *name);

int findSubgrodditById(SubgrodditList *s, char *id);

void createSubgroddit(SubgrodditList *s, char *name);

Subgroddit* getSubgrodditAt(List l, int idx);

void viewSubgroddit(SubgrodditList *s, PostList *l, UserList *ul, char *name, char *mode, char *order);

void freeSubgrodditList(SubgrodditList *s);

void initSubgrodditList(SubgrodditList *s);

// Handler functions for command dispatcher
void handleCreateSubgroddit();
void handleViewSubgroddits();

#endif
