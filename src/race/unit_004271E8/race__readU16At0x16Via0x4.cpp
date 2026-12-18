#include "types.h"

struct Inner { char pad[0x16]; u16 unk16; };
struct Obj { char pad0[0x4]; Inner *inner; };

extern "C" u16 race__readU16At0x16Via0x4(Obj *arg0) {
    return arg0->inner->unk16;
}
