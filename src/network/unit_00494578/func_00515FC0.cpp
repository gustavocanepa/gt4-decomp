#include "types.h"
#include "sync_entry.h"
typedef void (*Fn)(u32, s32);

extern "C" SyncEntry *func_00515DD8(s32 arg1);
extern "C" Fn D_00854170[];

extern "C" void func_00515FC0(u32 arg0, s32 arg1) {
    if (arg0 < 0x40) {
        SyncEntry *p = func_00515DD8(arg1);
        if (p != 0) {
            Fn fn = D_00854170[p->layout];
            if (fn != 0) {
                fn(arg0, arg1);
            }
        }
    }
}
