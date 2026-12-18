#include "types.h"

struct Obj { char pad[0x104]; s32 unk104; };

extern "C" s32 ui__add0x8ToInput(s32 arg0);

extern "C" s32 ui__forwardWordAt0x104ToAdd0x8ToInput(Obj *arg0) {
    return ui__add0x8ToInput(arg0->unk104);
}
