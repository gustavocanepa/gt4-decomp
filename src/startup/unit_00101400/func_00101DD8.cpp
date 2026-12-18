#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 func_00101900();                            /* extern */
s32 func_00101950();                            /* extern */
s32 func_001019C0();                            /* extern */
s32 func_00101A48();                            /* extern */
s32 startup__forwardToNoOp();                            /* extern */
s32 func_00101B10();                            /* extern */
s32 func_001027D0();                            /* extern */

void func_00101DD8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    func_001027D0();
    func_00101B10();
    func_00101A48();
    func_00101950();
    func_001019C0();
    func_00101900();
    startup__forwardToNoOp();
}
