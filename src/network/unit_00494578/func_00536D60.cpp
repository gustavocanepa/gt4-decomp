#include "sync_entry.h"
extern "C" int func_00536D60(unsigned a, int b) {
    int ok1 = a < 0x1000;
    if (!ok1) return 0x17;
    int ok2 = (unsigned)b < 0x40;
    if (!ok2) return 0x17;
    {
        SyncState *o = D_0064B4B4;
        SyncSession *y = o->session;
        if (y == 0) return 0;
        SyncEntry *e = o->f28(a);
        if (e == 0) return 10;
        int t = e->holder;
        if (t != -1) {
            if (t != y->id) return 8;
        }
        int *p = &e->maskLow;
        if (b >= 0x20) {
            p = &e->maskHigh;
            b = b / 2;
        }
        *p |= 1U << b;
        return 0;
    }
}
