#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

u16 ui__readWordAt0xA4_00206860(void);
u16 ui__readWordAt0x5C_0025C2F8(u16);
s32 ui__testBit22At0x98(u16);
s32 func_00229C50(void) {
    u16 var_s0;
    var_s0 = ui__readWordAt0xA4_00206860();
    while (var_s0 != 0) {
        if (ui__testBit22At0x98(var_s0) != 0) {
            return 1;
        }
        var_s0 = ui__readWordAt0x5C_0025C2F8(var_s0);
    }
    return 0;
}
