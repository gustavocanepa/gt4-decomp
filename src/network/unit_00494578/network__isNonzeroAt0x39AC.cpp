#include "types.h"

struct Obj { char pad[0x39AC]; s32 unk39AC; };

extern "C" s32 network__isNonzeroAt0x39AC(Obj *arg0) {
    return arg0->unk39AC != 0;
}
