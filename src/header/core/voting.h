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

#endif
