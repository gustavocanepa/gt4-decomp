#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 expat__initializeEncoding();                                /* extern */
s32 expat__externalEntityInitProcessor2(void *, s32, s32, s32);       /* extern */

extern char D_004CFD90[];
struct func_004CFD08_arg0 {
    char pad0[0x120];
    s32 unk120;
};

void func_004CFD08(struct func_004CFD08_arg0 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (expat__initializeEncoding() == 0) {
        arg0->unk120 = (s32)D_004CFD90;
        expat__externalEntityInitProcessor2(arg0, arg1, arg2, arg3);
    }
}
