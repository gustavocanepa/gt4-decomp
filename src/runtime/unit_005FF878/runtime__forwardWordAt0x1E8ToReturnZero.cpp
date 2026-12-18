#include "types.h"

struct Obj {
    char pad0[0x1E8];
    s32 unk1E8;
};

extern "C" s64 race__returnZero_0044A5A8(s32 arg0);

extern "C" s64 runtime__forwardWordAt0x1E8ToReturnZero(Obj *arg0) {
    return race__returnZero_0044A5A8(arg0->unk1E8);
}
