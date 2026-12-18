#include "types.h"

struct Obj;

extern "C" s32 race__readWordAt0x50Via0x8OrZero(Obj *arg0);

struct Ret {
    char pad[0x14];
    f32 unk14;
};

extern "C" f32 NormalCarGeometry__GetSteeringWheelNormal_Z(Obj *arg0) {
    return ((Ret *)race__readWordAt0x50Via0x8OrZero(arg0))->unk14;
}
