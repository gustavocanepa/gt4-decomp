/* compiler: ee-gcc2.96-nsa-as2004 */
/* Allocates a block of size bytes (rounded up to 16, plus a 16-byte header) from a stream's
   ring buffer. When the ring lacks room it waits on the stream queue (unless flags bit 0 asks
   not to block); a block that would run past the end of the ring is split, its tail placed at
   the ring start. Returns the block, or 0 when the stream is closed or no room was made. */
struct Block {
    int m0;
    int size;
    Block *next;
} __attribute__((packed));

struct Queue {
    void *head;
    void *tail;
};

struct Pool {
    int handle;
    Queue queue;
    char pad0[0x14 - 0xC];
    int owner;
    unsigned int flags;
    char *base;
    int capacity;
    int mask;
    int wp;
    int used;
    int free;
};

extern "C" int func_005B72A8(void);
extern "C" int func_005B72F8(void);
extern "C" int func_005549A0(Pool *, Queue *);

extern "C" Block *func_00554A58(Pool *p, int size, int flags)
{
    Block *b = 0;
    size = (size + 15) & ~15;
    int need = size + 16;
    func_005B72A8();
    if (p->flags & 1) {
        if (p->free < need && (flags & 1))
            goto out;
        int contig = p->capacity - p->wp;
        while (p->free < need || (contig < need && p->free < need + 16)) {
            if ((func_005549A0(p, &p->queue) & 1) == 0)
                goto out;
        }
        b = (Block *)(p->base + p->wp);
        if (contig >= need) {
            b->size = size;
            b->next = 0;
            p->wp += need;
            p->free -= need;
        } else {
            b->size = contig - 16;
            b->next = (Block *)p->base;
            Block *t = (Block *)p->base;
            t->size = size - b->size;
            t->next = 0;
            p->wp = t->size + 16;
            p->free = p->free - need - 16;
        }
        p->wp &= p->mask;
    }
out:
    func_005B72F8();
    return b;
}
