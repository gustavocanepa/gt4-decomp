/* libio (GNU iostream library, gcc 2000-10-03 snapshot): ostream::operator<<.
 * licence: libio (GPLv2 with the libio special exception, see THIRD_PARTY.md) */
#include "types.h"
void *memcpy(void *, const void *, unsigned int);

s32 func_00592418(void **, u64, s32);       /* extern */
s32 libio__ostream__flush(s32);                         /* extern */

struct func_00592860_temp_v1 {
    char pad0[0x4];
    s32 unk4;
    char pad8[0x12];
    u8 unk1A;
};

void **func_00592860(void **arg0, s64 arg1) {
    s32 temp_v0;
    s32 var_a0;
    struct func_00592860_temp_v1 *temp_v1;

    temp_v1 = *arg0;
    var_a0 = 0;
    if (temp_v1->unk1A == 0) {
        temp_v0 = temp_v1->unk4;
        if (temp_v0 != 0) {
            libio__ostream__flush(temp_v0);
        }
        var_a0 = 1;
    }
    if (var_a0 != 0) {
        func_00592418(arg0, (u64) (arg1 << 0x20) >> 0x20, 0);
    }
    return arg0;
}
