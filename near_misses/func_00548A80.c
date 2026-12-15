/* NOT MATCHING: 11 of 167 instructions differ. Not part of the build. */
/* LRU sector cache lookup: binary search of the {stamp,key,buf} table, eviction of the least recently used entry
 * when full, sorted insert, then func_00548640(buf, key, 0x800, arg1). Remaining: the original reloads g->clock on
 * every pass of the eviction scan (gcse hoists it here; an unknown alias base for the scan's store brings the reload
 * back but keeps a pointer in s0), plus a v0/v1 swap in the tmp.stamp = g->clock++ block. */
#include "types.h"

typedef struct {
    u32 stamp;
    u32 key;
    s32 buf;
} Ent;

struct Blk {
    s32 cap;
    s32 count;
    u32 clock;
    Ent *tab;
    s32 base;
};

extern struct Blk D_0064C3D0;
int func_00548640(s32, u32, s32, s32);

s32 func_00548A80(u32 key, s32 arg1) {
    struct Blk *g = &D_0064C3D0;
    Ent *tab;
    Ent *e;
    Ent tmp;
    s32 n;
    s32 lo, hi, mid;
    s32 i, j, last;
    s32 cap;

    hi = g->count;
    lo = 0;
    tab = g->tab;
    n = hi;
    while (lo < hi) {
        mid = (lo + hi) >> 1;
        e = &tab[mid];
        if (key == e->key) {
            goto found;
        }
        if (key < e->key) {
            hi = mid;
        } else {
            lo = mid + 1;
        }
    }

    cap = g->cap;
    hi = n;
    tmp.stamp = g->clock++;
    tmp.key = key;
    if (cap != hi) {
        tmp.buf = g->base + hi * 0x800;
        last = hi - 1;
    } else {
        u32 best = 0;
        e = &tmp;
        j = 0;
        for (i = 0; i < hi; i++) {
            u32 age = g->clock - tab[i].stamp;
            if (best < age) {
                best = age;
                j = i;
                e->buf = tab[i].buf;
            }
        }
        last = hi - 2;
        hi = hi - 1;
        for (; j < last; j++) {
            tab[j] = tab[j + 1];
        }
    }

    for (i = 0; i < hi; i++) {
        if (tmp.key < tab[i].key) {
            break;
        }
    }
    e = &tab[i];
    for (j = last; i < j; j--) {
        tab[j] = tab[j - 1];
    }
    *e = tmp;
    hi++;
    g->count = hi;
    if (func_00548640(e->buf, key, 0x800, arg1) == 0) {
        e->key = -1;
        e->stamp = g->clock + 1;
        return 0;
    }
    return e->buf;
found:
    e->stamp = g->clock++;
    return e->buf;
}
