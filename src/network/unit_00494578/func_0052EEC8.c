#include "types.h"
#include "sync_entry.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 func_0052EEC8(SyncStartConfig *arg0) {
    s32 var_v0;

    var_v0 = 0x17;
    if (arg0 != NULL) {
        func_005A48D8(arg0, 0, 0x48);
        arg0->mode = SYNC_MODE_2;
        arg0->valid = 1;
        var_v0 = 0;
    }
    return var_v0;
}
