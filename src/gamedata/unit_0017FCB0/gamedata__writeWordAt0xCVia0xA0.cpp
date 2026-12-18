#include "types.h"

struct Inner {
    char pad[0xC];
    s32 unkC;
};

struct Obj {
    char pad[0xA0];
    Inner *unkA0;
};

extern "C" void gamedata__writeWordAt0xCVia0xA0(Obj *arg0, s32 arg1) {
    arg0->unkA0->unkC = arg1;
}
