#include "sync_entry.h"

extern "C" SyncPeer *func_00535C88(SyncSession *, unsigned int);
extern "C" int func_0051B900(int *out, SyncSession *ctx, unsigned int index) {
    if (!out) return 0x17;
    *out = 0;
    if (index < 0x40) {
        SyncPeer *p = func_00535C88(ctx, index);
        if (p) {
            *out = p->state;
        }
        return 0;
    }
    return 8;
}
