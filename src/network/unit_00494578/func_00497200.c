#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 func_004A4100(s32, s32, s32, s32);  /* extern */
s32 pgluTexSize_setTW_TH(s32, s32);                    /* extern */
s32 func_004A4550(s32, s32);            /* extern */
s32 pgluTexRegion_SetClampSettings(s32, s32, s32);       /* extern */
void func_004A4910();                            /* extern */

void func_00497200(s32 arg0, s32 arg1, s32 arg2) {
    func_004A4910();
    func_004A4100(0, arg0, 0, (arg1 + 0x3F) & ~0x3F);
    pgluTexSize_setTW_TH(arg1, arg2);
    pgluTexRegion_SetClampSettings(0, 0, arg1);
    pgluTexRegion_SetClampSettings(1, 0, arg2);
    func_004A4550(4, 1);
    func_004A4550(5, 1);
}
