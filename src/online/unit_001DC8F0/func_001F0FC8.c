#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 online__readWordFromGlobal0x6454D8();                                /* extern */
s32 func_004EF0F8(s32, s32);                    /* extern */

extern char D_00645440[];
s32 func_001F0FC8(s32 arg0, s32 arg1) {
    if (online__readWordFromGlobal0x6454D8() != 0) {
        return 1;
    }
    return func_004EF0F8((s32)D_00645440, arg1);
}
