#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 DynamicsConductor__dtor(void *, s32);             /* extern */
s32 RaceLicenseBGM__dtor(void *, s32);             /* extern */
s32 RaceLicenseDisplay__dtor(s32, s32);                /* extern */
s32 ResultLicense__dtor(void *, s32);             /* extern */
s32 RaceTrainingBase__dtor(void *, s32);             /* extern */
s32 func_005C1628(void *);                      /* extern */

extern char RaceTraining__vtable[];
extern char DynamicsConductorLicense__vtable[];
struct DynamicsConductorLicense__structor_2_temp_v1 {
    char pad0[0x10140];
    s32 unk10140;
};

struct RaceTrainingDtorLayout {
    char pad0[0x64];
    s32 unk64;
};

void RaceTraining__dtor(void *self, s32 deleteFlags) {
    struct DynamicsConductorLicense__structor_2_temp_v1 *temp_v1;

    ((struct RaceTrainingDtorLayout *)self)->unk64 = (s32)RaceTraining__vtable;
    RaceLicenseDisplay__dtor(self + 0x23F5C, 2);
    ResultLicense__dtor(self + 0x23938, 2);
    temp_v1 = self + 0x137F0;
    temp_v1->unk10140 = (s32)DynamicsConductorLicense__vtable;
    DynamicsConductor__dtor(temp_v1, 0);
    RaceLicenseBGM__dtor(self + 0x12600, 2);
    RaceTrainingBase__dtor(self, 0);
    if (deleteFlags & 1) {
        func_005C1628(self);
    }
}
