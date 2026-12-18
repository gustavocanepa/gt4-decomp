#include "types.h"

struct Obj {
    char pad[0x10];
    s32 unk10;
};

extern "C" void race__writeWordAt0x10Via0x0(Obj **arg0, s32 arg1) {
    (*arg0)->unk10 = arg1;
}
