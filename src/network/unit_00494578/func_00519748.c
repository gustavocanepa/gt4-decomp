#include "sync_entry.h"

SyncPeer *func_00535C88(SyncSession *, unsigned int);
int func_00518B58(SyncSession *, int);
int func_00519748(SyncSession *object, unsigned int skip, int *out) {
    unsigned int best = 0x0fffffff;
    int i;
    SyncPeer *p;
    int index;
    SyncState *g;
    void (*cb)(SyncHostEvent *);
    if (skip >= 64) return 0x17;
    if (!out) return 0x17;
    *out = 0x100;
    if (!object) return 0x17;
    for (i = 0; i < 64; i++) {
        if (skip != i) {
            p = func_00535C88(object, i);
            if (p && p->state == 4) {
                unsigned int v = p->word1C;
                if (v != 0 && v < best) {
                    *out = i;
                    best = v;
                }
            }
        }
    }
    if (*out != 0x100) {
        p = func_00535C88(object, *out);
        if (!p) return 0x17;
        index = *out;
        p->state = SYNC_PEER_5;
        func_00518B58(object, index);
        g = D_0064B4B4;
        cb = g->onHost;
        if (cb) {
            SyncHostEvent e;
            e.session = object;
            e.index = *out;
            e.context = g->hostContext;
            cb(&e);
        }
    }
    return 0;
}
