#include "gt4/RaceSolitaire.h"
typedef int s32;

extern void *D_00620000;
extern void *RaceSolitaire__vtable;
extern "C" void GranTurismo4__GameObjectBase__delControl(void *, void *);
extern "C" void free(void *);
extern "C" void func_003BDA40(void *, s32);
extern "C" void func_003467A0(void *, s32);
extern "C" void SPEC_DATABASE__CarEquipments__setVariationOrder(void *, s32);
extern "C" void RaceInput__dtor(void *, s32);
extern "C" void func_0055FA30(void *, s32);
extern "C" void SimplePause__dtor(void *, s32);
extern "C" void RaceBasic__dtor(void *, s32);
extern "C" void func_005C1628(void *);
struct VEntry_vcall_0 { short delta; short index; void (*fn)(void *, s32); };
static inline void vcall_0(char *o, s32 a0) {
    VEntry_vcall_0 *e = (VEntry_vcall_0 *)(*(char **)(o + 0x35cc) + 0x8);
    e->fn(o + e->delta, a0);
}

extern "C" void RaceSolitaire__dtor(void *self, s32 deleteFlags) {
    ((struct RaceSolitaire *)self)->unk64 = &RaceSolitaire__vtable;
    GranTurismo4__GameObjectBase__delControl(self, (char *)self + 0xe48c);
    if (((struct RaceSolitaire *)self)->unkF0EC != 0) {
        if (*(void **)((char *)&D_00620000 + 0x1f20) == 0) {
            free(((struct RaceSolitaire *)self)->unkF0EC);
        }
    }
    if (((struct RaceSolitaire *)self)->unkF100 != 0) {
        vcall_0((char *)*(void **)((char *)self + 0xf100), 0x3);
    }
    func_003BDA40((char *)self + 0xf058, 0x2);
    func_003467A0((char *)self + 0xefe0, 0x2);
    func_003467A0((char *)self + 0xef70, 0x2);
    SPEC_DATABASE__CarEquipments__setVariationOrder((char *)self + 0xedc0, 0x2);
    SPEC_DATABASE__CarEquipments__setVariationOrder((char *)self + 0xec10, 0x2);
    RaceInput__dtor((char *)self + 0xea2c, 0x2);
    RaceInput__dtor((char *)self + 0xe84c, 0x2);
    RaceInput__dtor((char *)self + 0xe66c, 0x2);
    RaceInput__dtor((char *)self + 0xe48c, 0x2);
    func_0055FA30((char *)self + 0xe44c, 0x2);
    SimplePause__dtor((char *)self + 0xe440, 0x2);
    RaceBasic__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return func_005C1628(self);
    }
}
