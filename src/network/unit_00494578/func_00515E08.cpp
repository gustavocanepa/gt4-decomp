#include "types.h"
#include "sync_entry.h"
extern SyncSession *D_00854150;
extern "C" SyncEntry *func_00515DD8(u32) throw();
extern "C" s32 func_00515E08(u16 *arg0) {
    u32 i = 0;
    if (arg0 == 0) return 0x17;
    SyncSession **global = &D_00854150;
    *arg0 = 0;
    SyncSession *g = *global;
    if (g == 0) return 0;
    if (g->id == 0x100) return 8;
    do {
        SyncEntry *it = func_00515DD8(i++);
        if (it != 0 && (u8)(it->attr2 - 3) < 2 && g->id == it->owner) {
            *arg0 += 1;
        }
    } while (i < SYNC_ENTRY_COUNT);
    return 0;
}
