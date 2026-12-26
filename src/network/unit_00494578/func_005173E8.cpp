#include "player_range.h"
#include "sync_entry.h"
struct Out { char flags[8]; int count; int index; };
extern "C" SyncEntry *func_00515DD8(unsigned int) throw();
extern "C" PlayerRange *func_0051B8A8(void *, unsigned int);
extern "C" void func_00531E60(Out *, int);
extern "C" void func_005173E8(Out *out, unsigned int arg1) {
    SyncState *g = &D_00854038;
    SyncSession *o = g->session;
    if (o) {
        SyncEntry *n = func_00515DD8(arg1);
        if (n) {
            SyncFilter cb = g->filters[n->filter];
            out->count = o->peerCount;
            out->index = -1;
            for (int i = 0; i < 8; i++) out->flags[i] = 0;
            for (int i = 0; i < o->peerCount; i++) {
                if (func_0051B8A8(o, i) && i != o->id && cb(i, arg1))
                    func_00531E60(out, i);
            }
        }
    }
}
