#include "types.h"
#include "sync_entry.h"

struct SyncPeerStatePacket { u8 b0, b1, b2, b3; };
extern "C" void func_0051B018(SyncSession *, u32, int, int);
extern "C" void func_005310D0(SyncSession *, unsigned int);
extern "C" SyncPeer *func_00535C88(SyncSession *, u32);
extern "C" s32 func_0051ADA0(SyncSession *arg0, s32 a1, int peer, void *payload) {
    u32 a2 = peer;
    SyncPeerStatePacket *m = (SyncPeerStatePacket *)payload;
    s32 ret = -1;
    if (arg0 != 0 && a2 < 0x40) {
        SyncPeer *e = func_00535C88(arg0, m->b1);
        if (e == 0) return -1;
        if (e->word20 == 0) return -1;
        u8 b0 = m->b0;
        s32 idx = arg0->id;
        e->state = (SyncPeerState)b0;
        if (idx == 0x100) return -1;
        func_005310D0(arg0, m->b1);
        SyncPeer *c = arg0->peers[idx];
        if (c->state == SYNC_PEER_5) func_0051B018(arg0, m->b1, m->b2, m->b3);
        ret = 4;
    }
    return ret;
}
