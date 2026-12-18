#include "gt4/RaceEntryCar.h"
typedef int s32;

extern void *D_0065B7E0;
extern void *RaceEntryCar__vtable;
extern "C" void RaceEntryCar__clear(void *, s32);
extern "C" void func_003920A8(void *, s32);
extern "C" void RaceCarModel__dtor(void *, s32);
extern "C" void RaceLapTime__dtor(void *, s32);
extern "C" void RaceEntryInformation__dtor(void *, s32);
extern "C" void func_005C1628(void *);

extern "C" void RaceEntryCar__dtor(void *self, s32 deleteFlags) {
    ((struct RaceEntryCar *)self)->unk35CC = &RaceEntryCar__vtable;
    RaceEntryCar__clear(self, 0x1);
    func_003920A8((char *)self + 0x2900, 0x2);
    ((struct RaceEntryCar *)self)->unk2890 = &D_0065B7E0;
    RaceCarModel__dtor((char *)self + 0x11f0, 0x2);
    RaceLapTime__dtor((char *)self + 0x1a0, 0x2);
    RaceEntryInformation__dtor((char *)self + 0x20, 0x2);
    if ((deleteFlags & 0x1) != 0) {
        return func_005C1628(self);
    }
}
