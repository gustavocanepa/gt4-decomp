#include "types.h"
void *memcpy(void *, const void *, unsigned int);

s32 func_005760A8(s32, s32);                /* extern */
s32 func_005C1628(s32);                         /* extern */
s32 runtime__destroyAndDeleteIfOwned_0060F488(s32, s32);                /* extern */

void func_0060F270(s32 arg0, s32 arg1) {
    func_005760A8(arg0 + 0x2020, 2);
    runtime__destroyAndDeleteIfOwned_0060F488(arg0, 0);
    if (arg1 & 1) {
        func_005C1628(arg0);
    }
}
