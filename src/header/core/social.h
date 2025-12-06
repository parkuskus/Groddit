#ifndef CORE_SOCIAL_H
#define CORE_SOCIAL_H

#include "header/adt/adt-graph/adt-graph.h"

void PerintahFollow(Graph *G, UserMapping map, const char *current_user, const char *target_user);
void PerintahUnfollow(Graph *G, UserMapping map, const char *current_user, const char *target_user);
void PerintahFollowers(Graph G, UserMapping map, const char *current_user);
void PerintahFollowing(Graph G, UserMapping map, const char *current_user);
void PerintahRekomendasi(Graph G, UserMapping map, const char *current_user);
void handleSocial();
void handleFollow();
void handleUnfollow();
void handleFollowers();
void handleFollowing();
void handleReccomendation();
#endif