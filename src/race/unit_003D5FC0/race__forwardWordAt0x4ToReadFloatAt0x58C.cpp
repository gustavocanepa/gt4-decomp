#include "types.h"
typedef float f32;

struct Obj {
    char pad0[4];
    s32 unk4;
};

extern "C" f32 race__readFloatAt0x58C(s32 arg0);

extern "C" f32 race__forwardWordAt0x4ToReadFloatAt0x58C(Obj *arg0)
{
    return race__readFloatAt0x58C(arg0->unk4);
}
