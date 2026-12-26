#include "types.h"
#include "sync_entry.h"

extern SyncEntry *D_0085E670[];

extern "C" SyncEntry *func_00515DD8(u32 arg0) {
    if (arg0 < 0x1000U) {
        return D_0085E670[arg0];
    }
    return 0;
}
