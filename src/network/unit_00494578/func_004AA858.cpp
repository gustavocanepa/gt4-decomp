/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef signed char s8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;

struct Block {
    s8 used;
    s8 busy;
    s8 prev;
    s8 next;
    s8 below;
    s8 above;
    s16 size;
    s32 addr;
    s32 x0C;
    s32 x10;
};

struct BlockHeap {
    char pad[0xC38];
    Block blocks[32];
    s8 head;
    s8 tail;
    s8 pad2[5];
    s8 spare;
    u16 largest;
};

/* Take block k out of the free list and mark it unused. */
#define UNLINK_FREE(h, k)                                           do {                                                                s32 prev = (h)->blocks[k].prev;                                 s32 next = (h)->blocks[k].next;                                 if (prev >= 0) (h)->blocks[prev].next = next;                   else (h)->head = next;                                          if (next >= 0) (h)->blocks[next].prev = prev;                   else (h)->tail = prev;                                          (h)->blocks[k].used = 0;                                    } while (0)

extern "C" s32 func_004AA858(BlockHeap *h, s32 size) {
    if (h->largest < size) return -1;
    s32 best = -1;
    s32 largest = 0;
    s32 i;
    for (i = h->head; i >= 0; i = h->blocks[i].next) {
        s32 s = h->blocks[i].size;
        s32 rest = s - size;
        if (best < 0 && rest >= 0) {
            best = i;
            if (largest < rest) largest = rest;
        } else if (largest < s) {
            largest = s;
        }
    }
    h->largest = largest;
    if (h->blocks[best].size == size) {
        UNLINK_FREE(h, best);
        i = best;
    } else {
        s32 f = h->spare;
        if (f < 0) return -1;
        i = f;
        h->spare = h->blocks[i].next;
        s32 c = h->blocks[best].below;
        if (c >= 0) h->blocks[c].above = i;
        h->blocks[i].used = 0;
        h->blocks[i].addr = h->blocks[best].addr;
        h->blocks[i].above = best;
        h->blocks[i].below = c;
        h->blocks[i].size = size;
        h->blocks[best].addr += size << 11;
        h->blocks[best].below = i;
        h->blocks[best].size -= size;
    }
    h->blocks[i].x0C = 0;
    h->blocks[i].x10 = 0;
    h->blocks[i].busy = 0;
    return i;
}
