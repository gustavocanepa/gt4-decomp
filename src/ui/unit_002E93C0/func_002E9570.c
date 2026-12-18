#include "types.h"
void *memcpy(void *, const void *, unsigned int);

s32 ui__testBit3At0x9C(s32);                         /* extern */
s32 ui__testBit4At0x9C(s32);                         /* extern */

struct func_002E9570_arg0 {
    char pad0[0xC4];
    s32 unkC4;
};

void func_002E9570(struct func_002E9570_arg0 *arg0, s32 arg1) {
    if (arg0->unkC4 != 0) {
        ui__testBit4At0x9C(arg1);
        return;
    }
    ui__testBit3At0x9C(arg1);
}
