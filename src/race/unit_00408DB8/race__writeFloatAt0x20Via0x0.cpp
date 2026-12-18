#include "types.h"

struct Obj {
    char pad[0x20];
    f32 unk20;
};

extern "C" void race__writeFloatAt0x20Via0x0(Obj **arg0, f32 fparg0) {
    (*arg0)->unk20 = fparg0;
}
