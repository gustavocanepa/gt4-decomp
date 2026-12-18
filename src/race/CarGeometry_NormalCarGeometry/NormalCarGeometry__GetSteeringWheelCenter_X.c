#include "types.h"
#include "gt4/NormalCarGeometry.h"
void *memcpy(void *, const void *, unsigned int);

f32 func_0038CDE8(void *, f32);                     /* extern */
f32 *race__readWordAt0x50Via0x8OrZero();                               /* extern */

f32 NormalCarGeometry__GetSteeringWheelCenter_X(struct NormalCarGeometry *arg0, f32 fparg0) {
    f32 *temp_s0;

    if (arg0->unk4 == 0) {
        return *race__readWordAt0x50Via0x8OrZero();
    }
    temp_s0 = race__readWordAt0x50Via0x8OrZero();
    return *temp_s0 + func_0038CDE8(arg0, fparg0);
}
