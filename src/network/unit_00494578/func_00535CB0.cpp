extern "C" char *func_005316F8(unsigned) throw();
#include "sync_session.h"
extern "C" int func_00535CB0(SyncSession *obj, unsigned i, SyncPeer **out) {
    if (!out) return 23;
    *out = 0;
    if (i >= 64) return 23;
    if (!obj) return 10;
    if (!obj->peers[i]) {
        obj->peers[i] = (SyncPeer *)func_005316F8(sizeof(SyncPeer));
        if (!obj->peers[i]) return 22;
    }
    *out = obj->peers[i];
    return 0;
}
