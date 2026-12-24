/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 13 of 161 instructions differ (reported by contributor). Not part of the build. */
/* Releases a block of the scratchpad heap: takes it off its list, merges it with free address-order
   neighbours and appends the result to the free list. Names are inferred. */
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;

/* One record of the scratchpad block heap. A block is unused (0), on the free list (1) or in use;
   prev/next link it into its list, below/above are its address-order neighbours. */
struct Block {
    u8 state;
    s8 busy;
    s8 prev;
    s8 next;
    s8 below;
    s8 above;
    s16 size;
    int addr;
    int tag;
    int key;
};

struct BlockHeap {
    char pad[0xC38];
    Block blocks[32];
    s8 freeHead;
    s8 freeTail;
    char pad2[2];
    s8 usedHead;
    s8 usedTail;
    s8 index;
    s8 spare;
    u16 largest;
};

static inline void removeUsed(BlockHeap *h, int k) {
    int prev = h->blocks[k].prev;
    int next = h->blocks[k].next;
    if (prev >= 0) h->blocks[prev].next = next;
    else h->usedHead = next;
    if (next >= 0) h->blocks[next].prev = prev;
    else h->usedTail = prev;
    h->blocks[k].state = 0;
}

static inline void removeFree(BlockHeap *h, int k) {
    int prev = h->blocks[k].prev;
    int next = h->blocks[k].next;
    if (prev >= 0) h->blocks[prev].next = next;
    else h->freeHead = next;
    if (next >= 0) h->blocks[next].prev = prev;
    else h->freeTail = prev;
    h->blocks[k].state = 0;
}

static inline void appendFree(BlockHeap *h, int k) {
    int last = h->freeTail;
    if (last < 0) h->freeHead = k;
    else h->blocks[last].next = k;
    h->blocks[k].prev = last;
    h->blocks[k].next = -1;
    h->freeTail = k;
    h->blocks[k].state = 1;
}

/* Release the oldest in-use block: take it off the used list, merge it with a free neighbour below
   and/or above (the absorbed records go back to the spare list), put the result on the free list
   if it is not there yet and raise the largest free size if needed. */
extern "C" void func_004AAAF0(BlockHeap *h) {
    int i = h->usedHead;
    removeUsed(h, i);
    int below = h->blocks[i].below;
    int above = h->blocks[i].above;
    if (below >= 0 && h->blocks[below].state == 1) {
        h->blocks[below].size += h->blocks[i].size;
        h->blocks[below].above = above;
        if (above >= 0) h->blocks[above].below = below;
        h->blocks[i].next = h->spare;
        h->spare = i;
        i = below;
        below = h->blocks[i].below;
    }
    if (above >= 0 && h->blocks[above].state == 1) {
        h->blocks[above].size += h->blocks[i].size;
        h->blocks[above].addr = h->blocks[i].addr;
        h->blocks[above].below = below;
        if (below >= 0) h->blocks[below].above = above;
        if (h->blocks[i].state == 1) removeFree(h, i);
        h->blocks[i].next = h->spare;
        h->spare = i;
        i = above;
    }
    if (h->blocks[i].state == 0) appendFree(h, i);
    if (h->largest < h->blocks[i].size) h->largest = h->blocks[i].size;
}
