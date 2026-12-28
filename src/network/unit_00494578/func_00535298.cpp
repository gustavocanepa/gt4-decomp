#include "types.h"
#include "sync_entry.h"
struct Clock { char pad[0x5c]; u32 ticks; };
extern Clock *D_0064B47C;
extern u32 D_0064B4E0;
extern "C" void func_0053A7B8(u32 *);
extern "C" int func_00535010(int) throw();
extern "C" SyncPeer *func_00535C88(SyncSession *, u32);
extern "C" void func_00534B90(unsigned int) throw();
extern "C" int func_00535E30();
extern "C" int func_00536158(int);
extern "C" int func_00537E68();
extern "C" int func_005364A0();
extern "C" void func_00535298() {
    u32 first, now;
    func_0053A7B8(&first);
    if (func_00535010(1) == 0) {
        func_0053A7B8(&now);
        u32 *prev = &D_0064B4E0;
        Clock *clock = D_0064B47C;
        u32 time = now;
        u32 elapsed = time - *prev;
        u32 ticks = clock->ticks + elapsed;
        *prev = time;
        clock->ticks = ticks;
        SyncState *ctx = D_0064B4B4;
        if (ctx != 0) {
            SyncSession *list = ctx->session;
            if (list != 0) {
                if (ctx->word114 + 3000U < ticks && list->word144 == 1 && list->id < list->peerCount) {
                    for (int i = 0; i < list->peerCount; i++) {
                        SyncPeer *p = func_00535C88(list, i);
                        if (p != 0 && i != list->id && p->word20 != 0) func_00534B90(i);
                    }
                    if (D_0064B4B4 != 0) D_0064B4B4->word114 = D_0064B47C->ticks;
                }
                if (D_0064B4B4 != 0 && list->word144 == 1 && list->id < list->peerCount && D_0064B4B4->status108 != 0) {
                    D_0064B4B4->f9C();
                    D_0064B4B4->fA0();
                }
            }
        }
        if (func_00535E30() == 0 && func_00536158(1) == 0 && (D_0064B4B4 == 0 || D_0064B4B4->fA4() == 0) && func_00537E68() == 0) func_005364A0();
    }
}
