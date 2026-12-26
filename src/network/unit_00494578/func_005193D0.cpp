#include "types.h"
#include "player_range.h"
#include "sync_entry.h"
extern SyncSession *D_00854150;
extern "C" PlayerRange *func_0051B8A8(void *, u32);
extern "C" SyncEntry *func_00515DD8(u32);
extern "C" s32 func_0051BAE0(SyncSession *, s32);
extern "C" s32 func_005193D0(s32 arg) {
    SyncSession *o = D_00854150;
    if (o == 0) return 8;
    PlayerRange *s1 = func_0051B8A8(o, o->id);
    if (s1 == 0) return 0x15;
    SyncEntry *y = func_00515DD8(arg);
    if (y == 0) return 0x1E;
    if (y->holder != o->id) return 8;
    s1->word4 = arg;
    func_0051BAE0(o, -1);
    return 0;
}
