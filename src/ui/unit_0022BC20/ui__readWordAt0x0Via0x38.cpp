#include "types.h"

struct Obj { char pad[0x38]; s32 *unk38; };

extern "C" s32 ui__readWordAt0x0Via0x38(Obj *arg0) {
    return *arg0->unk38;
}
