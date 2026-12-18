#include "types.h"

struct S { char pad[0x48]; s32 unk48; };

extern "C" s32 network__readWordAt0x48(S *object) {
    return object->unk48;
}
