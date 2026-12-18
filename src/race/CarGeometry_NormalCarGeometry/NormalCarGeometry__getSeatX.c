#include "types.h"
void *memcpy(void *, const void *, unsigned int);
#include "m2c_macros.h"

f32 func_0038CDE8(s32, f32);                        /* extern */
void *race__readWordAt0x50Via0x8OrZero(s32);                           /* extern */
s32 DRIVERSUPPORT_NAME__GetMotoristDynamicParameter();                                /* extern */
f32 engine__readFloatAt0x58(s32);                             /* extern */

struct func_0038D130_temp_s0 {
    char pad0[0x34];
    f32 unk34;
};

f32 NormalCarGeometry__getSeatX(s32 arg0, s32 arg1, f32 fparg0) {
    f32 var_f20;
    s32 temp_v0;
    struct func_0038D130_temp_s0 *temp_s0;

    temp_v0 = DRIVERSUPPORT_NAME__GetMotoristDynamicParameter();
    if (temp_v0 != 0) {
        var_f20 = engine__readFloatAt0x58(temp_v0);
    } else {
        var_f20 = 0.0f;
    }
    if (arg1 != 0) {
        return M2C_FIELD(race__readWordAt0x50Via0x8OrZero(arg0), f32 *, 0x34) + var_f20;
    }
    temp_s0 = race__readWordAt0x50Via0x8OrZero(arg0);
    return temp_s0->unk34 + func_0038CDE8(arg0, fparg0);
}
