#include "types.h"

extern "C" void RaceCourse__clearData(char *arg0);
extern "C" void PitmenData__dtor(char *arg0, s32 arg1);
extern "C" void func_004072F0(char *arg0, s32 arg1);
extern "C" void engine__resetVptrAndDeleteIfOwned_004574A0(void *arg0, s32 arg1);
extern "C" void func_005C1628(char *arg0);

extern char RaceCourse__vtable[];
extern char D_0067E1F0[];

struct func_00394CB0_a {
    char pad0[0xB8];
    s32 unkB8;
};

struct func_00394CB0_b {
    s32 unk0;
};

void RaceCourse__dtor(char *self, s32 deleteFlags) {
    struct func_00394CB0_b *temp;

    ((struct func_00394CB0_a *)self)->unkB8 = (s32)RaceCourse__vtable;
    RaceCourse__clearData(self);
    temp = (struct func_00394CB0_b *)(self + 0x94);
    temp->unk0 = (s32)D_0067E1F0;
    engine__resetVptrAndDeleteIfOwned_004574A0(temp, 0);
    func_004072F0(self + 0x8C, 2);
    PitmenData__dtor(self + 0x1C, 2);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
