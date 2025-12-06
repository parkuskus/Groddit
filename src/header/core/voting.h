#ifndef CORE_VOTING_H
#define CORE_VOTING_H

#include "header/adt/adt-sederhana/vote.h"
#include "header/adt/adt-sederhana/post.h"
#include "header/adt/adt-sederhana/comment.h"
#include "header/core/database.h"
#include "header/utils/stringutils.h"
#include "header/utils/wordutils.h"

void handleUpvote();

void handleDownvote();

void handleUnvote();

// Explicit command handlers (post vs comment) to avoid ambiguous token parsing
void handleUpvotePost();
void handleDownvotePost();
void handleUnvotePost();

void handleUpvoteComment();
void handleDownvoteComment();
void handleUnvoteComment();

#endif
