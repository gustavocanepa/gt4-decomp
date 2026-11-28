/* compiler: ee-gcc2.96-as2004 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

struct A {
    char pad00[0x5C];
    u32 limit;
};
struct B {
    int state;
    char pad04[0x10];
    char queue[0x48];
    u16 sequence;
    char pad5E[0x16];
    u16 pending;
    char pad76[6];
    int retries;
};
struct Seg {
    void *base;
    int len;
};
struct Gather {
    Seg seg[8];
    int total;
    int count;
};
struct Entry {
    u8 busy;
    char pad01[0xB];
    u16 flags;
    char pad0E[2];
};
struct Node;
struct Link {
    int used;
    Node *next;
};
struct Node : Link, Entry {
    u16 header;
};

extern "C" int func_005288E8(void) throw();
extern "C" u16 func_00528770(u8 *) throw();
extern "C" Node *func_0052DD60(void *);
extern "C" int func_0052ADB8(Node *, int *);
extern "C" int func_0052AD00(A *, void *, u16, Node *, Gather *);
extern "C" void func_0052AA88(A *, B *, u16, int, u8 *);
extern "C" int func_0052AB68(A *, void *, Gather *, u16, int);



static inline Entry *entry(Node *n) {
    return n->used ? (Entry *)n : 0;
}

static inline u16 *same(u16 *n) { return n; }
static inline u16 *header(Node *n) { u16 *h = 0; if (n->used) h = same(&n->header); return h; }

extern "C" int func_00529770(A *self, B *peer, u16 flags, Gather *gather) {
    u8 trailer[4];
    /* Word-aligned so the header takes a 4-byte SImode slot; a struct (not a union)
       keeps the u16 alias set on the len load. */
    struct {
        u16 flags;
        u16 len;
    } __attribute__((aligned(4))) info;
    int extra;
    void *queue;
    Node *best = 0;
    Node *n;
    int result;

    if (!self) return 0xD2F2;
    if (!peer) return 0xD2F3;
    if (peer->state != 0xD) return 0xD2F3;
    if (!gather) return 2;
    if (gather->total == 0 || self->limit < (u32)gather->total) return 2;
    if (func_005288E8() != 1) flags &= 0x7FFF;
    u32 mode = flags;
    queue = peer->queue;
    n = func_0052DD60(queue);
    if (!n) return 3;
    do {
        Entry *e = entry(n);
        if (e) {
            u16 *h = header(n);
            if (h) {
                u16 kind = *h & 0xF800;
                u16 len = *h & 0x7FF;
                /* e is known non-null here, so the guard leaves no code; it makes the
                   call end its basic block (flow adds a `use` after it), which lengthens
                   e's live range by one insn and gives n the first saved register. */
                if (e) func_0052ADB8(n, &extra);
                if (e->busy == 0 && (e->flags & 0x8000) && extra == 0 && !(kind & 0x1000)) {
                    int bits = mode & 0x2000;
                    if (best && bits && (kind & 0x2000)) best = 0;
                    bits = (kind ^ mode) & 0xF000;
                    if (!bits && !best) {
                        if (!(self->limit < (u32)(len + gather->total))) best = n;
                    }
                }
            }
        }
        n = n->next;
    } while (n);
    if (best) {
        result = func_0052AD00(self, queue, mode, best, gather);
        if (result) return result;
    } else {
        func_0052AA88(self, peer, mode, gather->total, trailer);
        ((u8 *)&info.flags)[0] = trailer[0];
        ((u8 *)&info.flags)[1] = trailer[1];
        info.flags &= 0xF800;
        if (info.flags & 0x6000) info.len = 4;
        else info.len = 2;
        if (gather->count < 8) {
            gather->seg[gather->count].base = trailer;
            gather->seg[gather->count].len = info.len;
            gather->total = gather->total + info.len;
            gather->count = gather->count + 1;
        }
        result = func_0052AB68(self, queue, gather, 0x8000, 0);
        gather->count = gather->count - 1;
        gather->total = gather->total - gather->seg[gather->count].len;
        if (result != 0 && (mode & 0x4000)) {
            peer->pending = peer->pending + 0xFFFF;
            return result;
        }
        if (peer->sequence == 0 && (mode & 0x4000)) {
            peer->sequence = func_00528770(trailer);
        }
    }
    if (mode & 0x1000) peer->retries++;
    return 0;
}
