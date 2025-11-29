#include "utils/wordutils.h"

void wordToString(Word *w, char *out, int outSize) {
    if (outSize <= 0){
        return;
    }
    int i;
    for (i = 0; i < w->Length && i < outSize - 1; i++) {
        out[i] = w->TabWord[i];
    }
    out[i] = '\0';
}
