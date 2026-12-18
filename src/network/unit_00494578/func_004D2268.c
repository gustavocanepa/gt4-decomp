#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 expat__initializeEncoding();                                /* extern */
s32 expat__prologProcessor(void *, s32, s32, s32);       /* extern */

extern char D_004D2708[];
struct func_004D2268_arg0 {
    char pad0[0x120];
    s32 unk120;
};

void func_004D2268(struct func_004D2268_arg0 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (expat__initializeEncoding() == 0) {
        arg0->unk120 = (s32)D_004D2708;
        expat__prologProcessor(arg0, arg1, arg2, arg3);
    }
}
