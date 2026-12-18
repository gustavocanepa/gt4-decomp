#include "types.h"
void *memcpy(void *, const void *, unsigned int);

s32 ui__testBit13At0x98(s32);                             /* extern */
s32 ui__testBit14At0x98(s32);                             /* extern */
s32 func_002662A0(s32);                             /* extern */

s32 func_002073D8(s32 arg0, s32 arg1) {
    s32 var_v0;

    if ((ui__testBit13At0x98(arg1) == 0) && (ui__testBit14At0x98(arg1) != 0)) {
        if ((func_002662A0(arg0) == 0) || (var_v0 = 1, (func_002662A0(arg1) == 0))) {
            if ((func_002662A0(arg0) == 0) && (func_002662A0(arg1) == 0)) {
                return 1;
            }
            goto block_7;
        }
        /* Duplicate return node #8. Try simplifying control flow for better match */
        return var_v0;
    }
block_7:
    var_v0 = 0;
    return var_v0;
}
