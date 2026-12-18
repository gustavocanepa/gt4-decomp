#include "gt4/DynamicsConductorBattleMP.h"
typedef int s32;

extern "C" void DynamicsConductor__dtor(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *DynamicsConductorBattleMP__vtable;

extern "C" void DynamicsConductorBattleMP__structor_3(struct DynamicsConductorBattleMP *arg0, s32 arg1) {
    arg0->unk10140 = &DynamicsConductorBattleMP__vtable;
    DynamicsConductor__dtor(arg0, 0);
    if (arg1 & 1) {
        return func_005C1628(arg0);
    }
}
