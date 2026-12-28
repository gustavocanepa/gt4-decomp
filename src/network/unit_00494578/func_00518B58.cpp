#include "types.h"

#include "sync_entry.h"

extern "C" s32 func_00518B58(SyncSession *arg0, s32 arg1) {
    s32 var_v0;

    var_v0 = 0x17;
    if (arg0 != 0) {
        arg0->hostId = arg1;
        var_v0 = 0;
    }
    return var_v0;
}
