/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT ACCEPTED: matches only through constructs that steer the compiler (fail: label after a return; split len/score/z additions; single-use flags and x/y copies; mixed short/int positions). Rewritten naturally it is 230 of 360 instructions off. Not part of the build. */
/* Picks the best-ranked entry of a list (RANK plus the per-kind ADJ bonus, with +30 when the
 * entry's position passes func_004C9580) and hands it on to func_004C7478 / func_004C7140.
 * RANK and ADJ are expression macros used for the first entry and in the loop. The best entry `e`
 * only moves when the adjusted score improves (the original skips both updates on one branch).
 * The position locals are declared in their own blocks; `len` is read and then has the compare
 * result added, as two statements. */
typedef unsigned char u8;
typedef unsigned short u16;

typedef struct Info Info;
struct Info {
    char pad[4];
    u8 b4;
    u8 b5;
};

typedef struct Entry Entry;
struct Entry {
    unsigned flags;
    union {
        Info *info;
        struct {
            signed char b4;
            u8 kind;
            short h6;
        } s;
    } u;
    short h8;
    short hA;
    short hC;
    short hE;
};

typedef struct List List;
struct List {
    u8 len;
    Entry *entries;
    u16 count;
    List *next;
};

int func_004C0D30(int, u16 *, unsigned *, List **);
int func_004C2758(int, int, int, Entry *);
int func_004C4CB8(int);
int func_004C7140(int, void *, Entry *, Entry *, u8 *, u8, short, short, u8 *, int);
int func_004C7478(int, void *, u16 *, unsigned *, List *, u8 *, int, Entry *);
void func_004C8BB0(int, List *);
void *func_004C8C20(int, int);
void func_004C8C38(int, void *);
void func_004C94A0(unsigned *, const unsigned *, const unsigned *);
int func_004C9580(unsigned *, int);
void func_004C9658(int, unsigned *);

#define RANK(e) (((e)->flags & 0x100000) ? (e)->u.s.h6 : (((e)->flags & 0xC00000) ? 0 : ((e)->u.info->b5 & 0x1F)))
#define ADJ(e) (((e)->flags & 0x100000) ? 0 : (((e)->flags & 0xC00000) ? (e)->hC : (e)->h8))
/* 9-bit position code packed into the info bytes: low 6 bits of b4 above the top 3 bits of b5. */
static inline int infoPos(Info *i)
{
    int hi = (i->b4 & 0x3F) << 3;
    return (i->b5 >> 5) | hi;
}


static inline int entryPos(Entry *e)
{
    if (e->flags & 0x100000) return 8;
    if (e->flags & 0xC00000) return e->hA & 0x1FF;
    return infoPos(e->u.info);
}

int func_004C7B38(int ctx, u16 *text, unsigned *initial, u8 *data, void *head, Entry *last)
{
    unsigned bits0[12];
    unsigned bits1[12];
    unsigned bits2[12];
    List *list;
    int r;
    List *l;
    u8 len;
    int cmp;
    Entry *p;
    int pos;

    pos = -1;
    if (last) {
        if (last->flags & 0x100000) {
            u8 k = last->u.s.kind;
            if (k == 16 || k == 13) pos = 1;
        } else if (last->flags & 0xC00000) {
            pos = last->hA & 0x1FF;
        } else {
            pos = infoPos(last->u.info);
        }
    }
    func_004C9658(pos, bits0);
    r = func_004C0D30(ctx, text, initial, &list);
    if (r < 0) goto fail;
    cmp = 0;
    if (data) cmp = *data;
    if (list == 0) {
        int i;
        if (func_004C9580(initial, 8) != 1) return 0;
        i = 0;
        for (;;) {
            switch (func_004C4CB8(text[i])) {
            case 0:
                goto out;
            case 1: case 2: case 4: case 6: case 8: case 10:
            case 68: case 70: case 72: case 79:
                i++;
                continue;
            default:
                i++;
                goto out;
            }
        }
    out:
        list = (List *)func_004C8C20(ctx, 16);
        if (list == 0) return 0x80000306;
        p = (Entry *)func_004C8C20(ctx, 16);
        if (p == 0) {
            func_004C8C38(ctx, list);
            return 0x80000306;
        fail:
            func_004C8BB0(ctx, list);
            return r;
        }
        func_004C2758(1, i, 0, p);
        list->entries = p;
        list->count = 1;
        list->len = i;
        list->next = 0;
    }
    for (l = list; l != 0; l = l->next) {
        Entry *e;
        int n;
        short best, score, x;
        unsigned f;

        len = l->len; len += cmp;
        e = l->entries;
        p = e + 1;
        n = l->count - 1;
        x = len * 40 + RANK(e) * 2;
        best = x;
        {
            short pos0 = entryPos(e);
            if (func_004C9580(bits0, pos0)) best = x + 30;
            func_004C9658(pos0, bits2);
        }
        f = e->flags;
        if (f & 0xC00000) best += 30;
        score = best;
        score += ADJ(e);
        while (n-- != 0) {
            short y, b, z;
            y = len * 40 + RANK(p) * 2;
            b = y;
            {
                int pos1 = entryPos(p);
                if (func_004C9580(bits0, pos1)) b = y + 30;
                func_004C9658(pos1, bits1);
            }
            func_004C94A0(bits2, bits1, bits2);
            if (e->flags & 0xC00000) b += 30;
            z = b;
            z += ADJ(p);
            if (best < b) best = b;
            /* e tracks the entry with the best adjusted score so far. */
            if (score < z) {
                score = z;
                e = p;
            }
            p++;
        }
        r = func_004C7478(ctx, head, text, bits2, l, data, cmp, e);
        if (r < 0) goto fail;
        r = func_004C7140(ctx, head, e, 0, 0, len, best, score, data, cmp);
        if (r < 0) goto fail;
    }
    func_004C8BB0(ctx, list);
    return 0;
}
