#include "types.h"
#include "sync_session.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 func_00516130(int);                         /* extern */

s32 func_00519B78(SyncSession *arg0, s32 arg1, s32 arg2, void *payload) {
    u16 *arg3 = (u16 *)payload;
    func_00516130(*arg3);
    return 2;
}
