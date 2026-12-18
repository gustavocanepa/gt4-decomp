#include "types.h"
#include "gt4/NormalCarGeometry.h"
void *memcpy(void *, const void *, unsigned int);
#include "m2c_macros.h"

f32 func_0038CDE8(void *, f32);                     /* extern */
s32 race__readWordAt0x50Via0x8OrZero(void *);                          /* extern */
s32 DRIVERSUPPORT_NAME__GetMotoristDynamicParameter();                                /* extern */
f32 engine__readFloatAt0x5C(s32);                             /* extern */

f32 NormalCarGeometry__GetStepPosition_X(struct NormalCarGeometry *arg0, s32 arg1, f32 fparg0) {
    f32 var_f20;
    s32 temp_s0;
    s32 temp_v0;

    temp_v0 = DRIVERSUPPORT_NAME__GetMotoristDynamicParameter();
    if (temp_v0 != 0) {
        var_f20 = engine__readFloatAt0x5C(temp_v0);
    } else {
        var_f20 = 0.0f;
    }
    if (arg1 == 0) {
        var_f20 = -var_f20;
    }
    if (arg0->unk4 == 0) {
        return M2C_FIELD(((arg1 * 0xC) + race__readWordAt0x50Via0x8OrZero(arg0)), f32 *, 0x1C) + var_f20;
    }
    temp_s0 = race__readWordAt0x50Via0x8OrZero(arg0);
    return M2C_FIELD(((arg1 * 0xC) + temp_s0), f32 *, 0x1C) + func_0038CDE8(arg0, fparg0);
}
