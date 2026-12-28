#include "types.h"
#include "sync_entry.h"


extern "C" SyncEntry *func_00515DD8(u32 arg1);
extern "C" SyncLayoutCallback D_00854170[];

extern "C" void func_00515FC0(u32 arg0, s32 arg1) {
    if (arg0 < 0x40) {
        SyncEntry *p = func_00515DD8(arg1);
        if (p != 0) {
            SyncLayoutCallback fn = D_00854170[p->layout];
            if (fn != 0) {
                fn(arg0, arg1);
            }
        }
    }
}
