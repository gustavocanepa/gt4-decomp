/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "conversion_candidate.h"

extern "C" Candidate *func_004C8C20(ConversionContext *, int);
extern "C" void func_004C4070(void *, const void *, int);
static inline int small_count(Entry *it) {
    if (it->flags & ENTRY_INDEXED) return it->u.indexed.length;
    return it->u.word->bytes[3] & 0xF;
}
static inline short base_of(Entry *it, int count) {
    int base = count * 40;
    if (!(it->flags & ENTRY_INDEXED)) return base + (it->u.word->bytes[5] & 0x1F) * 2;
    return count * 40;
}
static inline short end_of(Entry *it, int base) {
    if (it->flags & ENTRY_INDEXED) {
        int v = base + it->indexedAdjustment;
        return v;
    } else {
        int w = base + it->wordAdjustment;
        return w;
    }
}
extern "C" int func_004C81D8(ConversionContext *ctx, Candidate **list, int n, Entry *it, Prefix *prefix) {
    Candidate *head = *list;
    while (n-- != 0) {
        int count;
        int score;
        int rank;
        Candidate *node;
        if (it->flags & ENTRY_GENERATED) {
            count = it->u.generated.length;
        } else {
            count = small_count(it);
        }
        node = func_004C8C20(ctx, 0x20);
        if (node == 0) return 0x80000300;
        node->length = count;
        node->second = 0;
        func_004C4070(node, it, 0x10);
        if (prefix) {
            node->prefixLength = prefix->length;
            node->length += prefix->length;
        } else {
            node->prefixLength = 0;
        }
        if (it->flags & ENTRY_GENERATED) {
            score = it->u.generated.rank;
            rank = score;
        } else {
            score = base_of(it, node->length);
            rank = score;
            score = end_of(it, score);
        }
        node->rank = rank;
        it++;
        node->score = score;
        if (head == 0) {
            node->next = 0;
            head = node;
        } else if (head->score < score || (head->score == score && head->prefixLength > node->prefixLength)) {
            node->next = head;
            head = node;
        } else {
            Candidate *prev;
            Candidate *cur;
            for (prev = head, cur = prev->next; ; cur = prev->next) {
                if (cur) {
                    if (cur->score < score || (cur->score == score && node->prefixLength < cur->prefixLength)) {
                        node->next = cur;
                        prev->next = node;
                        break;
                    }
                    prev = cur;
                } else {
                    prev->next = node;
                    node->next = 0;
                    break;
                }
            }
        }
    }
    *list = head;
    return 0;
}
