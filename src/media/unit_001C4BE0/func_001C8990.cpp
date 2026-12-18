#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 func_00100C38(s32);                     /* extern */
s32 startup__writeWordAtGlobal0x6186E4(s32);                     /* extern */
s32 func_0010AF10(s32);                     /* extern */
s32 func_004A1638(s32);                     /* extern */
s32 pglSyncV(s32);                     /* extern */

void func_001C8990(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    func_0010AF10(1);
    pglSyncV(3);
    func_00100C38(3);
    startup__writeWordAtGlobal0x6186E4(2);
    func_004A1638(0x16);
}
