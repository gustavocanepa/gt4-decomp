#include "types.h"
#include "peer_message.h"
#include "player_range.h"
#include "sync_entry.h"
extern "C" void func_00518FA8(PlayerRange *);
extern "C" PlayerRange *func_0051B8A8(void *, u32);
extern "C" PlayerRange *func_0051B968(void *, u32);
extern "C" int func_0051BAE0(SyncSession *, int);
extern "C" SyncPeer *func_00535C88(SyncSession *, u32);
extern "C" void func_00518EE0(SyncSession *arg0, u32 arg1) {
    PlayerRange *p;
    if (arg1 < 0x40 && arg0 != 0) {
        p = func_0051B8A8(arg0, arg1);
        if (p == 0) p = func_0051B968(arg0, arg1);
        if (func_00535C88(arg0, arg1) != 0) {
            p->joinTime = D_0064B47C->time;
            func_00518FA8(p);
            SyncState *g = D_0064B4B4;
            if (g->onPlayer != 0) {
                SyncPlayerEvent m;
                void *d = g->playerContext;
                m.type = 0;
                m.session = arg0;
                m.player = arg1;
                m.context = d;
                g->onPlayer(&m);
            }
            func_0051BAE0(arg0, arg1);
        }
    }
}
