/* NOT ACCEPTED: matches only through constructs that steer the compiler (g2 alias and hand-built Sub view at +8; g alias beside direct use; p/n double names; redundant length guard). Rewritten naturally it is 205 of 242 instructions off. Not part of the build. */
/* Creates a network entry in the first free slot of the manager's current range: allocates the 0x44-byte entry and
 * its four buffers (two of the record's size, one of n150 ints and one of the record's length in ints), fills its
 * fields from the arguments, copies the name and optional source data, and returns the slot index in *out. When any
 * allocation fails everything is released and the slot's table entry, flag and the top index are restored.
 * Returns 0, 0x13 (no free slot), 0x15, 0x16 (out of memory) or 0x17 (bad arguments). Written in C with the default
 * compiler: the typed buffer fields and strict aliasing give the original's load and store order, and the rollback
 * flag store goes through the Sub view of D_00854038 so no separate %hi is hoisted. */
#include "types.h"
struct N { unsigned char kind, b1, b2, b3; int m4, m8; char name[0xF]; unsigned char b1B; char *x1C; char *x20; char pad24[8]; int m2C; int m30; int m34; int *x38; int *x3C; char pad40[4]; };
struct Mgr { char pad[0x104]; int count; char pad108[0x48]; int n150; };
struct Rec { int size; int len; char pad[0x220]; };
struct Range { char pad[8]; int start; int len; };
struct Sub { char pad0[0x82F0]; struct Rec recs[16]; char padx[0xA630 - 0x82F0 - 16*0x228]; struct N *table[0x1000]; signed char flags[0x1000]; };
struct G { char pad0[0x104]; int top; char pad108[0x10]; struct Mgr *mgr; char pad11c[0x81DC]; struct Rec recs[16]; char padt[0xA638 - 0x82F8 - 16*0x228]; struct N *table[0x1000]; };
struct Other { char pad[0x5c]; int value; };
extern struct G D_00854038;
extern struct Other *D_0064B47C;
struct Range *func_0051B8A8(struct Mgr *, int);
void *func_005316F8(int);
void func_00531738(void *);
void *func_005A48D8(void *, int, unsigned int);
char *func_005A6AB0(char *, const char *, unsigned int);
void *func_005A4724(void *, const void *, unsigned int);

int func_00516B40(int *out, int a1, int a2, int a3, int a4, int a5, int a6, void *src, const char *name, u32 index) {
    struct N *n = 0;
    struct N *p;
    void *q;
    struct G *g;
    struct G *g2;
    struct Mgr *mgr;
    struct Range *r;
    struct Rec *rec;
    struct Rec *recs;
    int i, idx, size, saved, len;
    struct Sub *s;
    signed char state;

    if (out == 0) return 0x17;
    *out = -1;
    if (name == 0) return 0x17;
    if (index >= 16) return 0x17;
    g = &D_00854038;
    mgr = g->mgr;
    if (mgr == 0) return 0x17;
    if (mgr->count == 0x100) return 0x15;
    r = func_0051B8A8(mgr, mgr->count);
    if (r == 0) return 0x15;
    len = r->len;
    if (len <= 0) return 0x13;
    recs = g->recs;
    rec = recs + index;
    for (i = 0; i < len; i++) {
        idx = i + r->start;
        if ((u32)idx >= 0x1000) continue;
        g2 = &D_00854038;
        s = (struct Sub *)((int)g2 + 8);
        state = s->flags[idx];
        if (state == 2) continue;
        saved = D_00854038.top;
        size = s->recs[index].size;
        p = (struct N *)func_005316F8(0x44);
        n = p;
        if (p == 0) return 0x16;
        s->table[idx] = p;
        s->flags[idx] = 2;
        if (D_00854038.top < idx + 1) D_00854038.top = idx + 1;
        if (a1 == 2) p->m4 = -1; else p->m4 = mgr->count;
        p->m8 = mgr->count;
        n->b2 = a2;
        n->b3 = a6;
        n->b1 = a4;
        n->m2C = D_0064B47C->value + a3;
        n->x1C = func_005316F8(size);
        n->x20 = func_005316F8(size);
        n->x38 = func_005316F8(mgr->n150 * 4);
        q = func_005316F8(rec->len * 4);
        n->x3C = q;
        if (n->x1C == 0 || n->x20 == 0 || n->x38 == 0 || q == 0) {
            func_00531738(&n->x1C);
            func_00531738(&n->x20);
            func_00531738(&n->x38);
            func_00531738(&n->x3C);
            func_00531738(&n);
            D_00854038.top = saved;
            D_00854038.table[idx] = 0;
            ((struct Sub *)((char *)&D_00854038 + 8))->flags[idx] = state;
            return 0x16;
        }
        func_005A48D8(n->x38, 0, mgr->n150 * 4);
        func_005A48D8(n->x3C, 0, rec->len * 4);
        func_005A6AB0(n->name, name, 0xF);
        n->b1B = 0;
        n->kind = index;
        n->m34 = 0;
        n->m30 = a5;
        if (src != 0) func_005A4724(n->x1C, src, size);
        *out = idx;
        return 0;
    }
    return 0x13;
}
