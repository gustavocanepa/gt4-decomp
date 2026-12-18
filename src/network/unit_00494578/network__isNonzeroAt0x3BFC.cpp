#include "types.h"

struct Obj4F4AF0 {
    char pad[0x3BFC];
    s32 unk3BFC;
};

extern "C" s32 network__isNonzeroAt0x3BFC(Obj4F4AF0 *arg0) {
    return arg0->unk3BFC != 0;
}
