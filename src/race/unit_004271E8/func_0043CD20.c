#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 race__resetVptrAndDeleteIfOwned_00438AA0(s32 *, s32);              /* extern */
s32 race__destroyAndDeleteIfOwned_0043BB58(void *, s32);             /* extern */
s32 race__destroyAndDeleteIfOwned_0043C468(void *, s32);             /* extern */
s32 race__destroyAndDeleteIfOwned_0043C700(void *, s32);             /* extern */
s32 race__destroyAndDeleteIfOwned_0043CA10(s32, s32);                /* extern */
s32 func_005C1628(s32 *);                       /* extern */

extern char D_00687FF0[];
void func_0043CD20(s32 *arg0, s32 arg1) {
    *arg0 = (s32)D_00687FF0;
    race__destroyAndDeleteIfOwned_0043CA10(arg0 + 0x23, 2);
    race__destroyAndDeleteIfOwned_0043C700(arg0 + 0x19, 2);
    race__destroyAndDeleteIfOwned_0043C468(arg0 + 0x12, 2);
    race__destroyAndDeleteIfOwned_0043BB58(arg0 + 0x6, 2);
    race__resetVptrAndDeleteIfOwned_00438AA0(arg0, 0);
    if (arg1 & 1) {
        func_005C1628(arg0);
    }
}
