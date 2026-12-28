#include "types.h"
#include "sync_entry.h"

extern "C" void func_00536C40(s32 arg0, s32 arg1, SyncSession *arg2) {
    s32 m = arg0 & 0xFFFF;

    if (arg2->word158 == 2) {
        SyncState *o = D_0064B4B4;
        if (o != 0 && arg1 != 0 && o->status108 != 0 && arg2 != 0) {
            o->fE4(arg2, m);
        }
    }
}
