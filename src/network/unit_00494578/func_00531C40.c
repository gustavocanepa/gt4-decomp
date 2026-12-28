/* compiler: ee-gcc2.96-nosib */
#include "types.h"
#include "sync_session.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

SyncPeer *func_00535C88(SyncSession *, u32);                                /* extern */
void *func_005A48D8(void *, int, unsigned int);       /* extern */

void func_00531C40(SyncSession *arg0, u32 arg1) {
    SyncPeer *temp_v0;

    temp_v0 = func_00535C88(arg0,arg1);
    if (temp_v0 != 0) {
        func_005A48D8(temp_v0, 0, 0x2C);
    }
}
