#include "types.h"

struct Obj_00396B20 {
    char pad0[0xD8];
    s32 mD8;
};

extern "C" void engine__writeWordAtGlobal0x623894(s32 on);
extern "C" void func_00396B80(Obj_00396B20 *o, s32 a, s32 b, f32 lo, f32 hi);

extern "C" void func_00396B20(Obj_00396B20 *o, s32 b) {
    engine__writeWordAtGlobal0x623894(0);
    func_00396B80(o, o->mD8, b, 0x1.a36e2ep-14f, 1000.0f);
    engine__writeWordAtGlobal0x623894(1);
}
