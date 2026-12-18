#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

void RaceDisplayObjectBase__dtor(void *, s32);             /* extern */
s32 func_005C1628(void *);                      /* extern */

extern char RacePriusPanel__vtable[];
extern char RacePanel__vtable[];
extern char RacePriusHybridDisplay__vtable[];
extern char RaceValueDisplayBase__vtable[];
extern char RaceDigitalSpeedmeter__vtable[];
struct func_005FA350_temp_a0 {
    char pad0[0x14];
    s32 unk14;
};
struct func_005FA350_temp_v0 {
    char pad0[0x14];
    s32 unk14;
};
struct func_005FA350_temp_a0_2 {
    char pad0[0x14];
    s32 unk14;
};
struct func_005FA350_temp_v1 {
    char pad0[0x14];
    s32 unk14;
};

struct func_005FA350_arg0 {
    char pad0[0x14];
    s32 unk14;
};

void RacePriusPanel__dtor(void *self, s32 deleteFlags) {
    struct func_005FA350_temp_a0 *temp_a0;
    struct func_005FA350_temp_a0_2 *temp_a0_2;
    struct func_005FA350_temp_v0 *temp_v0;
    struct func_005FA350_temp_v1 *temp_v1;

    temp_a0 = self + 0x150;
    ((struct func_005FA350_arg0 *)self)->unk14 = (s32)RacePriusPanel__vtable;
    temp_a0->unk14 = (s32)RacePriusHybridDisplay__vtable;
    RaceDisplayObjectBase__dtor(temp_a0, 0);
    temp_v0 = self + 0xE0;
    temp_v0->unk14 = (s32)RaceValueDisplayBase__vtable;
    RaceDisplayObjectBase__dtor(temp_v0, 0);
    temp_a0_2 = self + 0x74;
    temp_a0_2->unk14 = (s32)RaceValueDisplayBase__vtable;
    RaceDisplayObjectBase__dtor(temp_a0_2, 0);
    temp_v1 = self + 0x3C;
    temp_v1->unk14 = (s32)RaceDigitalSpeedmeter__vtable;
    RaceDisplayObjectBase__dtor(temp_v1, 0);
    ((struct func_005FA350_arg0 *)self)->unk14 = (s32)RacePanel__vtable;
    RaceDisplayObjectBase__dtor(self, 0);
    if (deleteFlags & 1) {
        func_005C1628(self);
    }
}
