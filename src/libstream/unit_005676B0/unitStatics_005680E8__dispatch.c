/* compiler: ee-gcc2.96-nsa-nosib */
#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 libstream__clearWordPairAt0x4And0x0_005680D8(s32);                         /* extern */
s32 libstream__forwardToClearWordPairAt0x4And0x0(s32);                     /* extern */
s32 func_005760A8(s32, s32);            /* extern */

extern char D_00655320[];
extern char D_00655340[];
void unitStatics_005680E8__dispatch(s32 initialize, s32 priority) {
    s32 var_a0;
    s32 var_s0;
    s32 var_s1;

    if (priority == 0xFFFF) {
        if (initialize == 1) {
            var_s1 = 3;
            var_s0 = (s32)D_00655320;
            var_a0 = (s32)D_00655320;
            do {
                var_s0 += 8;
                var_s1 -= 1;
                libstream__clearWordPairAt0x4And0x0_005680D8(var_a0);
                var_a0 = var_s0;
            } while (var_s1 != -1);
        }
        if (priority == 0xFFFF) {
            if (initialize == 1) {
                libstream__forwardToClearWordPairAt0x4And0x0((s32)D_00655340);
            }
            if (initialize == 0) {
                func_005760A8((s32)D_00655340, 2);
            }
        }
    }
}
