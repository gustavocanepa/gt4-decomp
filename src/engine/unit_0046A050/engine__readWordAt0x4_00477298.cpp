#include "types.h"

struct S_00477298 { char pad[4]; s32 unk4; };

extern "C" s32 engine__readWordAt0x4_00477298(S_00477298 *object) {
    return object->unk4;
}
