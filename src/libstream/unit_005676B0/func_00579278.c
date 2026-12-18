#include "types.h"
void *memcpy(void *, const void *, unsigned int);

s32 acquireLock(s32);                         /* extern */
s32 releaseLock(s32);                         /* extern */

s32 func_00579278(s32 arg0, s32 arg1) {
    s32 temp_s0;
    s32 temp_s1;

    temp_s1 = arg0 + 0xC;
    acquireLock(temp_s1);
    temp_s0 = func_00579278(arg0, arg1);
    releaseLock(temp_s1);
    return temp_s0;
}
