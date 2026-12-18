/* compiler: ee-gcc2.96-nsa-nosib */
#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 acquireLock(s32);                         /* extern */
s32 releaseLock(s32);                         /* extern */
s32 libstream__clearWordPairAt0x4And0x0_0057CA70(s32);                         /* extern */

void func_00578FC0(s32 arg0) {
    s32 temp_s1;

    temp_s1 = arg0 + 0xC;
    acquireLock(temp_s1);
    libstream__clearWordPairAt0x4And0x0_0057CA70(arg0);
    releaseLock(temp_s1);
}
