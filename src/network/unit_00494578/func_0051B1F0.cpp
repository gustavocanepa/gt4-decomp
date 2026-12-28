#include "types.h"
#include "sync_entry.h"

extern "C" void func_00519468(SyncSession *arg0, s32 arg1);

extern "C" s32 func_0051B1F0(SyncSession *arg0, s32 arg1, s32 arg2, void *unused) {
    func_00519468(arg0, arg2);
    return 1;
}
