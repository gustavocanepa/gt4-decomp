#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 func_00559900(s32);                         /* extern */

extern char D_00650438[];
void unitStatics_00559D20__dispatch(s32 initialize, s32 priority) {
    s32 var_a0;
    s32 var_s0;
    s32 var_s1;

    if (priority == 0xFFFF) {
        if (initialize == 1) {
            var_s1 = 7;
            var_s0 = (s32)D_00650438;
            var_a0 = (s32)D_00650438;
            do {
                var_s0 += 0x18;
                var_s1 -= 1;
                func_00559900(var_a0);
                var_a0 = var_s0;
            } while (var_s1 != -1);
        }
    }
}
