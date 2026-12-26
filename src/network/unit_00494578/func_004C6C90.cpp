/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "conversion_candidate.h"

typedef unsigned short u16;
typedef short s16;
extern "C" {
int func_004C8ED0(u16 *);
Candidate *func_004C6C30(Candidate *, s16 *, int *);
unsigned *func_004C86E0(void *, int);
void func_004C9428(unsigned *, unsigned *, unsigned *);
int func_004C6C90(ConversionContext *ctx, u16 *text, unsigned *values, unsigned *initial, int depth, Candidate **cache, s16 *outScore, int *outLength, Candidate **out, Entry *last) {
    unsigned tmp[10];
    s16 score;
    Candidate *sub;
    int length;
    Candidate *node;
    Candidate *best;
    int bestScore;
    int n = func_004C8ED0(text);
    if (*cache == 0) {
        int err = func_004C6F00(ctx, text, values, initial, cache, last);
        if (err < 0) return err;
        if (*cache == 0) return 0x80000A01;
    }
    if (depth == 0) {
        *out = func_004C6C30(*cache, outScore, outLength);
        return 0;
    }
    best = 0;
    bestScore = 0;
    for (node = *cache; node; node = node->next) {
        length = node->length;
        if (length == n) {
            s16 k = node->rank;
            score = k;
            if (best == 0 || bestScore < score) {
                bestScore = score;
                best = node;
            }
        }
    }
    if (best) {
        *outLength = best->length;
        *outScore = best->rank;
        *out = best;
        return 0;
    }
    {
        for (node = *cache; node; node = node->next) {
            unsigned *v = func_004C86E0(ctx->dictionary, 1);
            if (v == 0) return 0x80000501;
            func_004C9428(tmp, v, values);
            length = 0;
            score = 0;
            Entry *entry = node->second ? node->second : &node->entry;
            int err = func_004C6C90(ctx, text + node->length, values, tmp, depth - 1, cache + node->length, &score, &length, &sub, entry);
            if (err < 0) return err;
            length += node->length;
            /* 64-bit scratch: a DImode copy is not put in the int sum's cse class, so the
               compares keep their own register (retail's daddu a2,a1). */
            long m = length;
            score += node->rank;
            if (best == 0) {
                *outLength = length;
                best = node;
                *outScore = score;
            } else if (*outLength < m) {
                *outLength = length;
                best = node;
                *outScore = score;
            } else if (m == *outLength && *outScore < score) {
                *outLength = length;
                best = node;
                *outScore = score;
            }
        }
    }
    *out = best;
    return 0;
}
}
