#include "types.h"

struct Obj { char pad[0x98]; s32 unk98; };

extern "C" s32 ui__testBit20At0x98(Obj *arg0) {
    return (arg0->unk98 >> 0x14) & 1;
}
