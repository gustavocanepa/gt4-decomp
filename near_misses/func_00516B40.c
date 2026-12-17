/* NOT ACCEPTED: matches only through constructs that steer the compiler (redundant length guard returning the same 0x13 as the fall-through; never-read initial n = 0; the record reached both through rec and through the full path). Rewritten naturally it is 205 of 242 instructions off. Not part of the build. */
/* Creates a network entry in the first free slot of the manager's current range: allocates the 0x44-byte entry and
 * its four buffers (two of the record's size, one of n150 ints and one of the record's length in ints), fills its
 * fields from the arguments, copies the name and optional source data, and returns the slot index in *out. When any
 * allocation fails everything is released and the slot's table entry, flag and the top index are restored.
 * Returns 0, 0x13 (empty range or no free slot), 0x15, 0x16 (out of memory) or 0x17 (bad arguments). The manager
 * state (top index, manager, records, entry table, slot flags) is a structure 8 bytes into D_00854038. */
#include "types.h"
struct N { unsigned char kind, b1, b2, b3; int m4, m8; char name[0xF]; unsigned char b1B; char *x1C; char *x20; char pad24[8]; int m2C; int m30; int m34; int *x38; int *x3C; char pad40[4]; };
struct Mgr { char pad[0x104]; int count; char pad108[0x48]; int n150; };
struct Rec { int size; int len; char pad[0x220]; };
struct Range { char pad[8]; int start; int len; };
struct Sub { char pad0[0xFC]; int top; char pad100[0x10]; struct Mgr *mgr; char pad114[0x82F0 - 0x114]; struct Rec recs[16]; char padx[0xA630 - 0x82F0 - 16*0x228]; struct N *table[0x1000]; signed char flags[0x1000]; };
struct G { int a, b; struct Sub sub; };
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
    struct Mgr *mgr;
    struct Range *r;
    struct Rec *rec;
    int i, idx, size, saved, len;
    signed char state;

    if (out == 0) return 0x17;
    *out = -1;
    if (name == 0) return 0x17;
    if (index >= 16) return 0x17;
    mgr = D_00854038.sub.mgr;
    if (mgr == 0) return 0x17;
    if (mgr->count == 0x100) return 0x15;
    r = func_0051B8A8(mgr, mgr->count);
    if (r == 0) return 0x15;
    len = r->len;
    if (len <= 0) return 0x13;
    rec = &D_00854038.sub.recs[index];
    for (i = 0; i < len; i++) {
        idx = i + r->start;
        if ((u32)idx < 0x1000) {
            state = D_00854038.sub.flags[idx];
            if (state == 2) continue;
            saved = D_00854038.sub.top;
            size = D_00854038.sub.recs[index].size;
            n = (struct N *)func_005316F8(0x44);
            if (n == 0) return 0x16;
            D_00854038.sub.table[idx] = n;
            D_00854038.sub.flags[idx] = 2;
            if (D_00854038.sub.top < idx + 1) D_00854038.sub.top = idx + 1;
            if (a1 == 2) n->m4 = -1; else n->m4 = mgr->count;
            n->m8 = mgr->count;
            n->b2 = a2;
            n->b3 = a6;
            n->b1 = a4;
            n->m2C = D_0064B47C->value + a3;
            n->x1C = func_005316F8(size);
            n->x20 = func_005316F8(size);
            n->x38 = func_005316F8(mgr->n150 * 4);
            n->x3C = func_005316F8(rec->len * 4);
            if (n->x1C == 0 || n->x20 == 0 || n->x38 == 0 || n->x3C == 0) {
                func_00531738(&n->x1C);
                func_00531738(&n->x20);
                func_00531738(&n->x38);
                func_00531738(&n->x3C);
                func_00531738(&n);
                D_00854038.sub.top = saved;
                D_00854038.sub.table[idx] = 0;
                D_00854038.sub.flags[idx] = state;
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
    }
    return 0x13;
}
