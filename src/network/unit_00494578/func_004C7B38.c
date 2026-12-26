/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "conversion_candidate.h"

/* Picks the best-ranked entry of every run at the start of a text and hands it on to
 * func_004C7478 and func_004C7140. When func_004C0D30 finds no run, one default run is built
 * from the leading characters of the text. An entry ranks by total length plus its own rank,
 * with +30 when its position is allowed after `last` and +30 for an indexed entry; its score
 * adds the adjustment for its kind. Returns 0, or a negative error after freeing the runs. */
typedef unsigned char u8;
typedef unsigned short u16;

int func_004C4CB8(int);
void *func_004C8C20(struct ConversionContext *, int);
void func_004C8C38(struct ConversionContext *, void *);
void func_004C94A0(unsigned *, const unsigned *, const unsigned *);
int func_004C9580(unsigned *, int);
int func_004C9658(short, unsigned *);

/* func_004C7478 uses 1, not 8, as the position of a generated entry. */
#define POSITION(e) \
    (((e)->flags & ENTRY_GENERATED) ? 8 \
     : (((e)->flags & ENTRY_INDEXED) ? ((e)->indexedPosition & 0x1FF) : wordPosition((e)->u.word)))

/* Length of the first syllable: any leading long-vowel mark (code 1) or small vowel, ya, yu, yo or
 * wa (the even codes and 79) is taken together with the character after it. */
static inline int leadingLength(const u16 *text)
{
    int i = 0;
    for (;;) {
        switch (func_004C4CB8(text[i])) {
        case 0:
            return i;
        case 1: case 2: case 4: case 6: case 8: case 10:
        case 68: case 70: case 72: case 79:
            i++;
            break;
        default:
            return i + 1;
        }
    }
}

int func_004C7B38(struct ConversionContext *context, u16 *text, unsigned *initial, struct Prefix *prefix,
                  struct Candidate **head, struct Entry *last)
{
    unsigned afterLast[10];
    unsigned afterEntry[10];
    unsigned afterRun[10];
    struct Run *runs;
    int r;
    struct Run *run;
    u8 length;
    int prefixLength;
    struct Entry *best;
    struct Entry *entry;
    short position;

    position = -1;
    if (last) {
        if (last->flags & ENTRY_GENERATED) {
            u8 kind = last->u.generated.kind;
            if (kind == 16 || kind == 13) position = 1;
        } else if (last->flags & ENTRY_INDEXED) {
            position = last->indexedPosition & 0x1FF;
        } else {
            position = wordPosition(last->u.word);
        }
    }
    func_004C9658(position, afterLast);
    r = func_004C0D30(context, text, initial, &runs);
    if (r < 0) {
        func_004C8BB0(context, runs);
        return r;
    }
    prefixLength = 0;
    if (prefix) prefixLength = prefix->length;
    if (runs == 0) {
        int defaultLength;
        if (func_004C9580(initial, 8) != 1) return 0;
        defaultLength = leadingLength(text);
        runs = (struct Run *)func_004C8C20(context, sizeof(struct Run));
        if (runs == 0) return CONVERSION_NO_MEMORY;
        entry = (struct Entry *)func_004C8C20(context, sizeof(struct Entry));
        if (entry == 0) {
            func_004C8C38(context, runs);
            return CONVERSION_NO_MEMORY;
        }
        func_004C2758(1, defaultLength, 0, entry);
        runs->u.entries = entry;
        runs->count = 1;
        runs->length = defaultLength;
        runs->next = 0;
    }
    for (run = runs; run != 0; run = run->next) {
        int n;
        short where;
        short bestRank, bestScore;

        length = run->length;
        length += prefixLength;
        best = run->u.entries;
        entry = best + 1;
        n = run->count - 1;
        bestRank = length * 40 + ENTRY_RANK(best) * 2;
        where = POSITION(best);
        if (func_004C9580(afterLast, where)) bestRank += 30;
        func_004C9658(where, afterRun);
        if (best->flags & ENTRY_INDEXED) bestRank += 30;
        bestScore = bestRank;
        bestScore += ENTRY_ADJUSTMENT(best);
        while (n-- != 0) {
            short rank, score;
            rank = length * 40 + ENTRY_RANK(entry) * 2;
            where = POSITION(entry);
            if (func_004C9580(afterLast, where)) rank += 30;
            func_004C9658(where, afterEntry);
            func_004C94A0(afterRun, afterEntry, afterRun);
            /* This tests the best entry so far, not the one being ranked. */
            if (best->flags & ENTRY_INDEXED) rank += 30;
            score = rank;
            score += ENTRY_ADJUSTMENT(entry);
            if (bestRank < rank) bestRank = rank;
            if (bestScore < score) {
                bestScore = score;
                best = entry;
            }
            entry++;
        }
        r = func_004C7478(context, head, text, afterRun, run, prefix, prefixLength, best);
        if (r < 0) {
            func_004C8BB0(context, runs);
            return r;
        }
        r = func_004C7140(context, head, best, 0, 0, length, bestRank, bestScore, prefix, prefixLength);
        if (r < 0) {
            func_004C8BB0(context, runs);
            return r;
        }
    }
    func_004C8BB0(context, runs);
    return 0;
}
