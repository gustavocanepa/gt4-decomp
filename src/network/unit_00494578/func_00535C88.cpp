#include "types.h"
#include "sync_entry.h"


extern "C" SyncPeer *func_00535C88(SyncSession *arg0, u32 arg1) {
    if (arg0 != 0 && arg1 < 0x40U) {
        SyncPeer **ptr = arg0->peers + arg1;
        return *ptr;
    }
    return 0;
}
