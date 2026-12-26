#include "types.h"

#include "sync_entry.h"

extern "C" s32 func_00515F98(s32 *arg0, SyncSession *arg1) {
    s32 result = 0x17;
    if (arg0 != 0) {
        s32 tmp = 0x100;
        *arg0 = tmp;
        if (arg1 != 0) {
            result = 0;
            tmp = arg1->hostId;
            *arg0 = tmp;
        }
    }
    return result;
}
