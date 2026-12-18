#include "types.h"

struct Obj_003F69C8 {
    u8 pad0[0x5B6];
    u8 unk5B6;
};

extern "C" s32 DynamicsConductor__CurrentLapTime_Normal(void *arg0, struct Obj_003F69C8 *arg1);
extern "C" s32 race__readWordAt0x71C(struct Obj_003F69C8 *arg0);

extern "C" s32 DynamicsConductorMachineTest__CurrentLapTime(void *arg0, struct Obj_003F69C8 *arg1) {
    if (arg1->unk5B6 != 0) {
        return race__readWordAt0x71C(arg1);
    }
    return DynamicsConductor__CurrentLapTime_Normal(arg0, arg1);
}
