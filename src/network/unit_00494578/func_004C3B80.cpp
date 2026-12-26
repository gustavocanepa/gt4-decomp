/* compiler: ee-gcc2.96-nogcse */
#include "conversion_allocator.h"
static inline int gap(int next, int pos, PoolEntry *p) {
    return next == 0xFFFF ? 0x1FFF - (pos + p->size) : next - (pos + p->size) - 1;
}
extern "C" int func_004C3B80(ConversionContext *pool, unsigned short *outPos, unsigned short *outEnd, unsigned short *need) throw() {
    int a = *need;
    int b = *pool->freeCount;
    PoolEntry *first;
    PoolEntry *p;
    int retries;
    int found;
    int want;
    PoolEntry *nodes;
    if (b < a + 1) return -1;
    {
        if (*pool->lastIndex + a + 1 < b) {
            first = pool->entries;
            retries = 1;
            p = first + *pool->lastIndex;
        } else {
            p = pool->entries;
            retries = 0;
            first = p;
        }
        want = a + 1;
        found = 0;
        for (;;) {
            while ((unsigned short)gap(a = p->next, b = p->index, p) < want) {
                if (a == 0xFFFF) goto end;
                do { nodes = first; } while (0);
                p = &nodes[p->next];
            }
            found = 1;
        end:
            if (found) break;
            if (retries <= 0) break;
        retries--;
            p = first;
        }
        if (found == 1) {
            *outPos = b;
            *outEnd = p->index + p->size + 1;
            return 0;
        }
    }
    return -1;
}
