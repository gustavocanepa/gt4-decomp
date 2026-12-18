#include "types.h"

struct Obj { char pad[0x58]; s32 unk58; };

extern "C" s32 ui__readWordAt0x58_0025C2E8(Obj *object) {
    return object->unk58;
}
