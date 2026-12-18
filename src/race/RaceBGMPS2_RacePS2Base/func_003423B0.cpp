#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 func_001056A0(s32);                         /* extern */
s32 pglColorMask1ui(s32);                     /* extern */
s32 func_004A3078(s32);                         /* extern */
s32 func_004A3230(s32);                     /* extern */

void func_003423B0(s32 arg0, s32 arg1) {
    pglColorMask1ui(-1);
    func_004A3078(arg1);
    func_001056A0(arg0);
    func_004A3230(1);
}
