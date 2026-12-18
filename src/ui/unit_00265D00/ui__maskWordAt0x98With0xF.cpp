#include "types.h"

struct Obj { char pad[0x98]; s32 unk98; };

extern "C" s32 ui__maskWordAt0x98With0xF(Obj *arg0) {
    return arg0->unk98 & 0xF;
}
