#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 race__writeFloatTripleAt0x10_0x8_0xC(s32);                         /* extern */
s32 func_0036FDF0(s32);                         /* extern */

void RacePhotoModeCameraManager__virtual_58(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0xE28;
    race__writeFloatTripleAt0x10_0x8_0xC(temp_s0);
    func_0036FDF0(temp_s0);
}
