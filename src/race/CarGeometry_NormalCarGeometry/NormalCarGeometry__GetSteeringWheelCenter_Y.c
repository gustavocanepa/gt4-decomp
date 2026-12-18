#include "types.h"
#include "gt4/NormalCarGeometry.h"
void *memcpy(void *, const void *, unsigned int);
#include "m2c_macros.h"

f32 func_0038CE98(void *, f32);                     /* extern */
void *race__readWordAt0x50Via0x8OrZero();                              /* extern */

struct NormalCarGeometry__virtual_11_temp_s0 {
    char pad0[0x4];
    f32 unk4;
};

f32 NormalCarGeometry__GetSteeringWheelCenter_Y(struct NormalCarGeometry *arg0, f32 fparg0) {
    struct NormalCarGeometry__virtual_11_temp_s0 *temp_s0;

    if (arg0->unk4 == 0) {
        return M2C_FIELD(race__readWordAt0x50Via0x8OrZero(), f32 *, 4);
    }
    temp_s0 = race__readWordAt0x50Via0x8OrZero();
    return temp_s0->unk4 + func_0038CE98(arg0, fparg0);
}
