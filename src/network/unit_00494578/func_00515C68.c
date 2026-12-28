#include "types.h"
#include "sync_entry.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);
#include "m2c_macros.h"

s32 func_00535780(s32);                             /* extern */
s32 func_00536CF8();                                /* extern */
s32 func_00536D38();                                /* extern */

s32 func_00515C68(u32 arg0, SyncLayoutCallback arg1, SyncLayoutChangeCallback arg2, SyncLayoutCallback arg3) {
    s32 temp_s0;
    s32 temp_v0;
    s32 var_v0;

    var_v0 = func_00535780(func_00536CF8());
    if (var_v0 == 0) {
        temp_s0 = D_0064B4B4->f74(arg0, arg1, arg2, arg3);
        temp_v0 = func_00535780(func_00536D38());
        var_v0 = (temp_v0 == 0) ? temp_s0 : temp_v0;
    }
    return var_v0;
}
