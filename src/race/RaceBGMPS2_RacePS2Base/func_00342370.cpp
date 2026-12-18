#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 pglColorMask1ui(s32);                     /* extern */
s32 func_004A3078(s32);                         /* extern */
s32 func_004A3230(s32);                     /* extern */

void func_00342370(s32 arg0) {
    pglColorMask1ui(0xFF000000);
    func_004A3078(arg0);
    func_004A3230(1);
    pglColorMask1ui(-1);
}
